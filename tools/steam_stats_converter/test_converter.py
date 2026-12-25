#!/usr/bin/env python3
"""Synthetic tests for schema type detection and UserGameStats round-tripping."""

import contextlib
import hashlib
import io
import json
import random
import re
import shutil
import struct
import tempfile
import unittest
from pathlib import Path

from steam_stats_converter import (
    _find_steam_root,
    _find_steamid3,
    _sid3_to_sid64,
    _write_vdf_root,
    achievement_progress_state,
    cmd_gse2st,
    cmd_st2gse,
    find_schema,
    find_ugs,
    parse_schema,
    parse_schema_groups,
    parse_ugs,
    parse_vdf,
    schema_ach_group_ids,
)

APPID = 1234
SID3 = 5678


def _display(name):
    return {
        "name": {"english": name},
        "desc": {"english": name + " description"},
        "hidden": 0,
    }


def _make_schema() -> bytes:
    stats = {
        "0": {"type": "INT", "name": "GamesPlayed", "default": 0},
        "1": {
            "type": "GROUPACHIEVEMENTS",
            "bits": {"0": {"name": "ACH_GROUP", "groupid": 1,
                           "display": _display("Group Achievement")}},
        },
        "2": {
            "type": "ACHIEVEMENTS",
            "bits": {
                "0": {"name": "ACH_ONE", "groupid": 2, "display": _display("One"),
                      "progress": {"value": {"operation": "statvalue", "operand1": "GamesPlayed"},
                                   "min_val": 0, "max_val": 100}},
                "1": {"name": "ACH_TWO", "groupid": 2, "display": _display("Two"),
                      "progress": {"value": {"operation": "statvalue", "operand1": "GamesPlayed"},
                                   "min_val": 0, "max_val": 100}},
            },
        },
        "3": {
            "type_int": 5,
            "bits": {"0": {"name": "ACH_GROUP_NUM", "groupid": 2,
                           "display": _display("Numeric Group")}},
        },
        "4": {"type_int": 2, "name": "FloatStat", "default": 1.5},
    }
    groups = {
        "1": {"name": {"english": "Group One"}, "dlcappid": 9001, "order": 0},
        "2": {"name": {"english": "Group Two"}, "order": 1},
    }
    return _write_vdf_root(str(APPID), {"stats": stats, "groups": groups})


def _make_ugs() -> bytes:
    float_raw = struct.unpack("<I", struct.pack("<f", 2.5))[0]
    cache = {
        "crc": 0,
        "PendingChanges": 5,
        "0": {"data": 42},
        "1": {"data": 1, "AchievementTimes": {"0": 1700000000}},
        "2": {"data": 2},  # bitmask-only unlock (ACH_TWO bit 1)
        "3": {"data": 1},  # numeric GROUPACHIEVEMENTS, bitmask-only
        "4": {"data": float_raw},
    }
    return _write_vdf_root("cache", cache)


class ConverterTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        self.steam_root = self.root / "steam"
        self.stats_dir = self.steam_root / "appcache" / "stats"
        self.stats_dir.mkdir(parents=True)
        self.schema_path = self.stats_dir / ("UserGameStatsSchema_%d.bin" % APPID)
        self.ugs_path = self.stats_dir / ("UserGameStats_%d_%d.bin" % (SID3, APPID))
        self.schema_path.write_bytes(_make_schema())
        self.ugs_path.write_bytes(_make_ugs())

    def tearDown(self):
        self.tmp.cleanup()

    def test_schema_parses_group_achievements_and_numeric_types(self):
        appid, achievements, stats = parse_schema(str(self.schema_path))
        self.assertEqual(appid, APPID)
        self.assertEqual(
            {a.api for a in achievements},
            {"ACH_GROUP", "ACH_ONE", "ACH_TWO", "ACH_GROUP_NUM"},
        )
        self.assertEqual({s.name for s in stats}, {"GamesPlayed", "FloatStat"})
        self.assertEqual({s.name: s.gtype for s in stats},
                         {"GamesPlayed": "INT", "FloatStat": "FLOAT"})
        self.assertEqual({a.api: a.groupid for a in achievements},
                         {"ACH_GROUP": "1", "ACH_ONE": "2",
                          "ACH_TWO": "2", "ACH_GROUP_NUM": "2"})

        groups = parse_schema_groups(str(self.schema_path), achievements)
        self.assertEqual([g["groupid"] for g in groups], ["1", "2"])
        self.assertEqual(groups[0]["name"], {"english": "Group One"})
        self.assertEqual(groups[0]["dlcappid"], 9001)
        self.assertEqual(groups[0]["order"], 0)
        self.assertEqual(groups[0]["achievementApiNames"], ["ACH_GROUP"])
        self.assertEqual(groups[1]["order"], 1)
        self.assertEqual(groups[1]["achievementApiNames"],
                         ["ACH_ONE", "ACH_TWO", "ACH_GROUP_NUM"])

    def test_parse_ugs_distinguishes_bitmask_only_achievements_from_stats(self):
        _, achievements, _ = parse_schema(str(self.schema_path))
        ugs = parse_ugs(str(self.ugs_path), schema_ach_group_ids(achievements))

        self.assertEqual(ugs.ach_masks["2"], 2)
        self.assertEqual(ugs.ach_masks["3"], 1)
        self.assertNotIn("2", ugs.stat_vals)
        self.assertNotIn("3", ugs.stat_vals)
        self.assertEqual(ugs.stat_vals["0"], 42)
        self.assertEqual(achievement_progress_state(ugs, "2", "1"), (True, None))
        self.assertEqual(achievement_progress_state(ugs, "2", "0"), (False, None))
        self.assertEqual(achievement_progress_state(ugs, "1", "0"), (True, 1700000000))

    def test_st2gse_and_gse2st_round_trip_bitmask_only_unlock(self):
        steamid64 = _sid3_to_sid64(SID3)
        gse_dir = self.root / "gse"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_st2gse(
                appid=APPID,
                steamid64=steamid64,
                steam_root=self.steam_root,
                out_dir=gse_dir,
                verbose=False,
                lang="english",
            )

        achs = json.loads((gse_dir / "achievements.json").read_text(encoding="utf-8"))
        self.assertTrue(achs["ACH_TWO"]["earned"])
        self.assertEqual(achs["ACH_TWO"]["earned_time"], 0)
        self.assertTrue(achs["ACH_GROUP"]["earned"])
        self.assertEqual(achs["ACH_GROUP"]["earned_time"], 1700000000)
        self.assertFalse(achs["ACH_ONE"]["earned"])
        self.assertEqual(achs["ACH_ONE"]["progress"], 42)
        self.assertEqual(achs["ACH_ONE"]["max_progress"], 100)
        self.assertEqual(achs["ACH_TWO"]["progress"], 100)
        self.assertEqual(achs["ACH_TWO"]["max_progress"], 100)
        for entry in achs.values():
            self.assertNotIn("groupid", entry)

        groups = json.loads(
            (gse_dir / "achievements.sets.json").read_text(encoding="utf-8"))
        self.assertEqual([g["groupid"] for g in groups], ["1", "2"])
        self.assertEqual(groups[0]["achievementApiNames"], ["ACH_GROUP"])
        self.assertEqual(groups[1]["achievementApiNames"],
                         ["ACH_ONE", "ACH_TWO", "ACH_GROUP_NUM"])

        stats = {s["name"]: s["value"] for s in
                 json.loads((gse_dir / "stats.json").read_text(encoding="utf-8"))}
        self.assertEqual(stats["GamesPlayed"], 42)
        self.assertEqual(stats["FloatStat"], 2.5)

        conv_path = self.root / "converted.bin"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_gse2st(
                appid=APPID,
                steamid64=steamid64,
                schema_path=self.schema_path,
                gse_dir=gse_dir,
                out_path=conv_path,
                verbose=False,
                ugs_path=self.ugs_path,
            )

        raw, _ = parse_vdf(conv_path.read_bytes())
        cache = raw["cache"]
        self.assertEqual(cache["0"]["data"], 42)
        self.assertEqual(cache["1"]["data"], 1)
        self.assertEqual(cache["1"]["pendingbits"], 1)
        self.assertEqual(cache["1"]["AchievementTimes"], {"0": 1700000000})
        self.assertEqual(cache["2"]["data"], 2)
        self.assertEqual(cache["2"]["pendingbits"], 2)
        self.assertNotIn("AchievementTimes", cache["2"])
        self.assertEqual(cache["3"]["data"], 1)
        self.assertNotIn("AchievementTimes", cache["3"])
        self.assertEqual(cache["4"]["data"],
                         struct.unpack("<I", struct.pack("<f", 2.5))[0])


HITMAN_APPIDS = (1659040, 863550, 236870, 203140, 6860, 6850, 427820)


def _normalized_cache(data: bytes) -> dict:
    raw, _ = parse_vdf(data)
    cache = raw.get("cache", {})
    normalized = {}
    for gid, gval in cache.items():
        if not isinstance(gval, dict):
            continue
        node = {k: v for k, v in gval.items() if k not in ("state", "pendingbits")}
        if node.get("data", 0) == 0:
            continue
        normalized[gid] = node
    return normalized


def _decode_stat(raw: int, gtype: str):
    if gtype in ("FLOAT", "AVGRATE"):
        return struct.unpack("<f", struct.pack("<I", raw & 0xFFFFFFFF))[0]
    return raw if raw < 0x80000000 else raw - 0x100000000


def _cache_contains(original_data: bytes, converted_data: bytes) -> bool:
    original = _normalized_cache(original_data)
    converted = _normalized_cache(converted_data)
    return all(converted.get(gid) == node for gid, node in original.items())


class HitmanLiveTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        steam_root = _find_steam_root()
        if steam_root is None:
            raise unittest.SkipTest("Steam installation not found")
        sid3 = _find_steamid3(steam_root)
        if sid3 is None:
            raise unittest.SkipTest("Steam user ID not found")
        sid64 = _sid3_to_sid64(sid3)
        cls.cases = []
        for appid in HITMAN_APPIDS:
            schema_path = find_schema(appid, steam_root)
            ugs_path = find_ugs(appid, sid64, steam_root)
            if schema_path and ugs_path:
                cls.cases.append((appid, sid3, schema_path, ugs_path))
        if not cls.cases:
            raise unittest.SkipTest("No local Hitman UserGameStats schema/user bins found")

    def test_hitman_round_trip_and_modification(self):
        for appid, sid3, schema_src, ugs_src in self.cases:
            with self.subTest(appid=appid), tempfile.TemporaryDirectory() as tmp_name:
                self._run_case(appid, sid3, schema_src, ugs_src, Path(tmp_name))

    def _run_case(self, appid, sid3, schema_src, ugs_src, tmp):
        steamid64 = _sid3_to_sid64(sid3)
        steam_root = tmp / "steam"
        stats_dir = steam_root / "appcache" / "stats"
        stats_dir.mkdir(parents=True)
        schema_path = stats_dir / schema_src.name
        ugs_path = stats_dir / ugs_src.name
        shutil.copy2(schema_src, schema_path)
        shutil.copy2(ugs_src, ugs_path)

        orig_schema_hash = hashlib.sha256(schema_src.read_bytes()).hexdigest()
        orig_ugs_hash = hashlib.sha256(ugs_src.read_bytes()).hexdigest()

        _, achievements, stats = parse_schema(str(schema_path))
        ach_groups = schema_ach_group_ids(achievements)
        orig_ugs = parse_ugs(str(ugs_path), ach_groups)
        orig_state = {
            a.api: achievement_progress_state(orig_ugs, a._group, a._bit)
            for a in achievements
        }

        gse_dir = tmp / "gse"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_st2gse(
                appid=appid,
                steamid64=steamid64,
                steam_root=steam_root,
                out_dir=gse_dir,
                verbose=False,
                lang="english",
            )

        serialized_achs = json.loads(
            (gse_dir / "achievements.json").read_text(encoding="utf-8"))
        self.assertEqual(set(serialized_achs), set(orig_state))
        for api, (earned, ts) in orig_state.items():
            entry = serialized_achs[api]
            self.assertEqual(bool(entry.get("earned")), earned, api)
            self.assertEqual(int(entry.get("earned_time", 0)), ts or 0, api)

        roundtrip_bin = tmp / "roundtrip.bin"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_gse2st(
                appid=appid,
                steamid64=steamid64,
                schema_path=schema_path,
                gse_dir=gse_dir,
                out_path=roundtrip_bin,
                verbose=False,
                ugs_path=ugs_path,
            )
        self.assertEqual(_normalized_cache(ugs_src.read_bytes()),
                         _normalized_cache(roundtrip_bin.read_bytes()))

        # Modify GSE data: unlock a locked achievement, retime another earned
        # achievement, clear one earned achievement, and change a stat if present.
        modified_achs = json.loads(json.dumps(serialized_achs))
        expected_state = dict(orig_state)
        earned_apis = [api for api, (earned, _ts) in orig_state.items() if earned]
        locked_apis = [api for api, (earned, _ts) in orig_state.items() if not earned]
        changed = False

        if earned_apis:
            cleared_api = earned_apis[0]
            modified_achs[cleared_api]["earned"] = False
            modified_achs[cleared_api]["earned_time"] = 0
            expected_state[cleared_api] = (False, None)
            changed = True
        if len(earned_apis) > 1:
            retimed_api = earned_apis[1]
            modified_achs[retimed_api]["earned"] = True
            modified_achs[retimed_api]["earned_time"] = 1760000001
            expected_state[retimed_api] = (True, 1760000001)
            changed = True
        if locked_apis:
            unlocked_api = locked_apis[0]
            modified_achs[unlocked_api]["earned"] = True
            modified_achs[unlocked_api]["earned_time"] = 1760000000
            expected_state[unlocked_api] = (True, 1760000000)
            changed = True

        self.assertTrue(changed, "Hitman test needs at least one achievement")
        (gse_dir / "achievements.json").write_text(
            json.dumps(modified_achs, indent=2), encoding="utf-8")

        modified_stat = None
        if stats:
            stats_entries = json.loads(
                (gse_dir / "stats.json").read_text(encoding="utf-8"))
            target = stats[0]
            entry = next(e for e in stats_entries if e["name"] == target.name)
            if target.gtype == "INT":
                entry["value"] = int(entry["value"]) + 7
            else:
                entry["value"] = float(entry["value"]) + 0.75
            modified_stat = (target, entry["value"])
            (gse_dir / "stats.json").write_text(
                json.dumps(stats_entries, indent=2), encoding="utf-8")

        modified_bin = tmp / "modified.bin"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_gse2st(
                appid=appid,
                steamid64=steamid64,
                schema_path=schema_path,
                gse_dir=gse_dir,
                out_path=modified_bin,
                verbose=False,
                ugs_path=ugs_path,
            )

        modified_ugs = parse_ugs(str(modified_bin), ach_groups)
        for a in achievements:
            self.assertEqual(
                achievement_progress_state(modified_ugs, a._group, a._bit),
                expected_state[a.api],
                a.api,
            )

        if modified_stat:
            target, expected_value = modified_stat
            raw = modified_ugs.stat_vals.get(target._group)
            self.assertIsNotNone(raw, target.name)
            actual_value = _decode_stat(raw, target.gtype)
            if target.gtype == "INT":
                self.assertEqual(actual_value, expected_value)
            else:
                self.assertAlmostEqual(actual_value, expected_value, places=5)

        raw_modified, _ = parse_vdf(modified_bin.read_bytes())
        cache = raw_modified.get("cache", {})
        for gid in ach_groups:
            if gid in cache:
                self.assertEqual(cache[gid].get("pendingbits"),
                                 cache[gid].get("data"), gid)

        # Re-import the modified bin and verify GSE files reflect the edits.
        ugs_path.write_bytes(modified_bin.read_bytes())
        gse_mod_dir = tmp / "gse_modified"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_st2gse(
                appid=appid,
                steamid64=steamid64,
                steam_root=steam_root,
                out_dir=gse_mod_dir,
                verbose=False,
                lang="english",
            )
        modified_serialized = json.loads(
            (gse_mod_dir / "achievements.json").read_text(encoding="utf-8"))
        for api, (earned, ts) in expected_state.items():
            entry = modified_serialized[api]
            self.assertEqual(bool(entry.get("earned")), earned, api)
            self.assertEqual(int(entry.get("earned_time", 0)), ts or 0, api)

        if modified_stat:
            target, expected_value = modified_stat
            stats_entries = json.loads(
                (gse_mod_dir / "stats.json").read_text(encoding="utf-8"))
            entry = next(e for e in stats_entries if e["name"] == target.name)
            if target.gtype == "INT":
                self.assertEqual(entry["value"], expected_value)
            else:
                self.assertAlmostEqual(entry["value"], expected_value, places=5)

        self.assertEqual(hashlib.sha256(schema_src.read_bytes()).hexdigest(), orig_schema_hash)
        self.assertEqual(hashlib.sha256(ugs_src.read_bytes()).hexdigest(), orig_ugs_hash)


class RandomizedLiveMutationTests(unittest.TestCase):
    SEED = 0x5EED1234

    @classmethod
    def setUpClass(cls):
        steam_root = _find_steam_root()
        if steam_root is None:
            raise unittest.SkipTest("Steam installation not found")
        sid3 = _find_steamid3(steam_root)
        if sid3 is None:
            raise unittest.SkipTest("Steam user ID not found")
        stats_dir = steam_root / "appcache" / "stats"
        if not stats_dir.is_dir():
            raise unittest.SkipTest("Steam appcache/stats directory not found")

        pattern = re.compile(r"UserGameStats_(\d+)_(\d+)\.bin$", re.IGNORECASE)
        cases = []
        for path in sorted(stats_dir.iterdir()):
            match = pattern.match(path.name)
            if not match or int(match.group(1)) != sid3:
                continue
            appid = int(match.group(2))
            schema_path = find_schema(appid, steam_root)
            if schema_path is None:
                continue
            _, achievements, _ = parse_schema(str(schema_path))
            ugs = parse_ugs(str(path), schema_ach_group_ids(achievements))
            if ugs.ach_masks or ugs.stat_vals:
                cases.append((appid, schema_path, path))

        if not cases:
            raise unittest.SkipTest("No local UserGameStats data found")
        cls.cases = cases
        cls.sid3 = sid3

    @staticmethod
    def _progress_bounds(ach):
        try:
            low = float(ach.prog_min)
            high = float(ach.prog_max)
        except (TypeError, ValueError):
            return None
        if not (high > low):
            return None
        return low, high

    def test_randomized_live_mutations_on_temp_copies(self):
        for appid, schema_src, ugs_src in self.cases:
            with self.subTest(appid=appid), tempfile.TemporaryDirectory() as tmp_name:
                self._run_case(appid, schema_src, ugs_src, Path(tmp_name))

    def _run_case(self, appid, schema_src, ugs_src, tmp):
        rng = random.Random(self.SEED ^ appid)
        steamid64 = _sid3_to_sid64(self.sid3)

        steam_root = tmp / "steam"
        stats_dir = steam_root / "appcache" / "stats"
        stats_dir.mkdir(parents=True)
        schema_path = stats_dir / schema_src.name
        ugs_path = stats_dir / ugs_src.name
        shutil.copy2(schema_src, schema_path)
        shutil.copy2(ugs_src, ugs_path)

        original_schema_bytes = schema_src.read_bytes()
        original_ugs_bytes = ugs_src.read_bytes()

        _, achievements, stats = parse_schema(str(schema_path))
        native_groups = parse_schema_groups(str(schema_path), achievements)
        groups_by_id = {g["groupid"]: g for g in native_groups}
        for ach in achievements:
            if ach.groupid is None:
                continue
            self.assertIn(ach.groupid, groups_by_id, ach.api)
            self.assertIn(ach.api, groups_by_id[ach.groupid]["achievementApiNames"], ach.api)
        ach_groups = schema_ach_group_ids(achievements)
        original_ugs = parse_ugs(str(ugs_path), ach_groups)
        original_state = {
            a.api: achievement_progress_state(original_ugs, a._group, a._bit)
            for a in achievements
        }

        gse_dir = tmp / "gse"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_st2gse(
                appid=appid,
                steamid64=steamid64,
                steam_root=steam_root,
                out_dir=gse_dir,
                verbose=False,
                lang="english",
            )

        baseline_achs = json.loads(
            (gse_dir / "achievements.json").read_text(encoding="utf-8"))
        self.assertEqual(set(baseline_achs), set(original_state))
        for api, (earned, ts) in original_state.items():
            entry = baseline_achs[api]
            self.assertEqual(bool(entry.get("earned")), earned, api)
            self.assertEqual(int(entry.get("earned_time", 0)), ts or 0, api)
            self.assertNotIn("groupid", entry)
        if native_groups:
            written_groups = json.loads(
                (gse_dir / "achievements.sets.json").read_text(encoding="utf-8"))
            self.assertEqual(written_groups, native_groups)

        roundtrip_bin = tmp / "roundtrip.bin"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_gse2st(
                appid=appid,
                steamid64=steamid64,
                schema_path=schema_path,
                gse_dir=gse_dir,
                out_path=roundtrip_bin,
                verbose=False,
                ugs_path=ugs_path,
            )
        self.assertTrue(
            _cache_contains(original_ugs_bytes, roundtrip_bin.read_bytes()),
            "round-trip lost or changed original groups for appid %d" % appid,
        )

        modified_achs = json.loads(json.dumps(baseline_achs))
        expected_state = dict(original_state)

        stats_entries = []
        stats_json_path = gse_dir / "stats.json"
        if stats:
            self.assertTrue(stats_json_path.is_file(), "stats.json was not generated")
            stats_entries = json.loads(stats_json_path.read_text(encoding="utf-8"))
        entry_by_name = {e["name"].lower(): e for e in stats_entries}
        stat_by_name = {s.name.lower(): s for s in stats}
        current_stat_values = {
            e["name"].lower(): e["value"] for e in stats_entries
        }
        modified_stats = {}

        # Choose locked achievements with a unique progress-linked stat and set
        # that stat strictly between min and max (partial, still locked).
        stat_usage = {}
        progress_info = {}
        for ach in achievements:
            if not ach.prog_stat_name:
                continue
            key = str(ach.prog_stat_name).lower()
            stat_usage[key] = stat_usage.get(key, 0) + 1
            stat = stat_by_name.get(key)
            bounds = self._progress_bounds(ach)
            if stat and bounds:
                progress_info[ach.api] = (ach, stat, bounds[0], bounds[1])

        partial_candidates = []
        for ach in achievements:
            if expected_state[ach.api][0]:
                continue
            info = progress_info.get(ach.api)
            if not info:
                continue
            _, stat, low, high = info
            if stat_usage.get(stat.name.lower(), 0) != 1:
                continue
            if stat.gtype == "INT":
                if int(high) - int(low) < 2:
                    continue
            elif not (high > low):
                continue
            partial_candidates.append(info)

        partial_targets = []
        if partial_candidates:
            count = rng.randint(1, min(2, len(partial_candidates)))
            partial_targets = rng.sample(partial_candidates, count)

        partial_target_apis = set()
        for ach, stat, low, high in partial_targets:
            key = stat.name.lower()
            entry = entry_by_name.get(key)
            if entry is None:
                continue
            current = current_stat_values.get(key)
            if stat.gtype == "INT":
                low_i, high_i = int(low), int(high)
                value = rng.randint(low_i + 1, high_i - 1)
                if current is not None and value == current:
                    value = low_i + 1 if low_i + 1 != current else high_i - 1
            else:
                value = low + (high - low) * rng.uniform(0.25, 0.75)
                if current is not None and abs(float(current) - value) < 1e-6:
                    value = low + (high - low) * 0.5
            entry["value"] = value
            current_stat_values[key] = value
            modified_stats[key] = (stat, value)
            partial_target_apis.add(ach.api)

        remaining_locked = [
            a for a in achievements
            if not expected_state[a.api][0] and a.api not in partial_target_apis
        ]
        if remaining_locked:
            count = rng.randint(1, min(2, len(remaining_locked)))
            for ach in rng.sample(remaining_locked, count):
                ts = rng.randint(1600000000, 1760000000)
                modified_achs[ach.api]["earned"] = True
                modified_achs[ach.api]["earned_time"] = ts
                expected_state[ach.api] = (True, ts)

        earned_now = [a for a in achievements if expected_state[a.api][0]]
        retimed_api = None
        if earned_now and rng.random() < 0.75:
            ach = rng.choice(earned_now)
            ts = rng.randint(1600000000, 1760000000)
            modified_achs[ach.api]["earned"] = True
            modified_achs[ach.api]["earned_time"] = ts
            expected_state[ach.api] = (True, ts)
            retimed_api = ach.api

        clear_candidates = [
            a for a in achievements
            if expected_state[a.api][0] and a.api != retimed_api
        ]
        if clear_candidates and rng.random() < 0.5:
            ach = rng.choice(clear_candidates)
            modified_achs[ach.api]["earned"] = False
            modified_achs[ach.api]["earned_time"] = 0
            expected_state[ach.api] = (False, None)

        linked_names = {
            str(a.prog_stat_name).lower()
            for a in achievements if a.prog_stat_name
        }
        free_stats = [
            s for s in stats
            if s.name.lower() not in linked_names
            and s.name.lower() in entry_by_name
            and s.name.lower() not in modified_stats
        ]
        if free_stats:
            count = rng.randint(1, min(2, len(free_stats)))
            for stat in rng.sample(free_stats, count):
                key = stat.name.lower()
                entry = entry_by_name[key]
                current = entry.get("value")
                if stat.gtype == "INT":
                    value = rng.randint(1, 100000)
                    if value == current:
                        value = value + 1 if value < 100000 else 1
                else:
                    value = rng.uniform(0.5, 500.0)
                    if current is not None and abs(float(current) - value) < 1e-6:
                        value += 0.25
                entry["value"] = value
                current_stat_values[key] = value
                modified_stats[key] = (stat, value)

        changed_achievements = any(
            expected_state[a.api] != original_state[a.api] for a in achievements
        )
        if not changed_achievements and not modified_stats:
            if earned_now:
                ach = rng.choice(earned_now)
                ts = rng.randint(1600000000, 1760000000)
                modified_achs[ach.api]["earned"] = True
                modified_achs[ach.api]["earned_time"] = ts
                expected_state[ach.api] = (True, ts)
            else:
                locked_now = [
                    a for a in achievements if not expected_state[a.api][0]
                ]
                if locked_now:
                    ach = locked_now[0]
                    ts = rng.randint(1600000000, 1760000000)
                    modified_achs[ach.api]["earned"] = True
                    modified_achs[ach.api]["earned_time"] = ts
                    expected_state[ach.api] = (True, ts)
                elif stats_entries:
                    stat = stats[0]
                    entry = entry_by_name.get(stat.name.lower())
                    if entry is not None:
                        if stat.gtype == "INT":
                            entry["value"] = int(entry["value"]) + 1
                        else:
                            entry["value"] = float(entry["value"]) + 0.25
                        modified_stats[stat.name.lower()] = (stat, entry["value"])
            changed_achievements = any(
                expected_state[a.api] != original_state[a.api] for a in achievements
            )
        self.assertTrue(
            changed_achievements or modified_stats,
            "no mutation was applied for appid %d" % appid,
        )

        (gse_dir / "achievements.json").write_text(
            json.dumps(modified_achs, indent=2), encoding="utf-8")
        if stats:
            (gse_dir / "stats.json").write_text(
                json.dumps(stats_entries, indent=2), encoding="utf-8")

        modified_bin = tmp / "modified.bin"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_gse2st(
                appid=appid,
                steamid64=steamid64,
                schema_path=schema_path,
                gse_dir=gse_dir,
                out_path=modified_bin,
                verbose=False,
                ugs_path=ugs_path,
            )

        modified_ugs = parse_ugs(str(modified_bin), ach_groups)
        for ach in achievements:
            self.assertEqual(
                achievement_progress_state(modified_ugs, ach._group, ach._bit),
                expected_state[ach.api],
                ach.api,
            )

        for ach, stat, low, high in partial_targets:
            earned, _ = achievement_progress_state(
                modified_ugs, ach._group, ach._bit)
            self.assertFalse(earned, "partial achievement was unlocked: " + ach.api)
            raw = modified_ugs.stat_vals.get(stat._group)
            self.assertIsNotNone(raw, stat.name)
            value = _decode_stat(raw, stat.gtype)
            self.assertGreater(value, low, stat.name)
            self.assertLess(value, high, stat.name)

        for key, (stat, expected_value) in modified_stats.items():
            raw = modified_ugs.stat_vals.get(stat._group)
            self.assertIsNotNone(raw, stat.name)
            actual_value = _decode_stat(raw, stat.gtype)
            if stat.gtype == "INT":
                self.assertEqual(actual_value, expected_value, stat.name)
            else:
                self.assertAlmostEqual(
                    actual_value, expected_value, places=4, msg=stat.name)

        raw_modified, _ = parse_vdf(modified_bin.read_bytes())
        cache = raw_modified.get("cache", {})
        for gid in ach_groups:
            if gid in cache:
                self.assertEqual(cache[gid].get("pendingbits"),
                                 cache[gid].get("data"), gid)

        # Import the modified bin back and verify the GSE files match.
        ugs_path.write_bytes(modified_bin.read_bytes())
        gse_mod_dir = tmp / "gse_modified"
        with contextlib.redirect_stdout(io.StringIO()):
            cmd_st2gse(
                appid=appid,
                steamid64=steamid64,
                steam_root=steam_root,
                out_dir=gse_mod_dir,
                verbose=False,
                lang="english",
            )
        modified_serialized = json.loads(
            (gse_mod_dir / "achievements.json").read_text(encoding="utf-8"))
        for api, (earned, ts) in expected_state.items():
            entry = modified_serialized[api]
            self.assertEqual(bool(entry.get("earned")), earned, api)
            self.assertEqual(int(entry.get("earned_time", 0)), ts or 0, api)

        if modified_stats:
            stats_entries = json.loads(
                (gse_mod_dir / "stats.json").read_text(encoding="utf-8"))
            mod_entry_by_name = {e["name"].lower(): e for e in stats_entries}
            for key, (stat, expected_value) in modified_stats.items():
                entry = mod_entry_by_name.get(key)
                self.assertIsNotNone(entry, stat.name)
                if stat.gtype == "INT":
                    self.assertEqual(entry["value"], expected_value, stat.name)
                else:
                    self.assertAlmostEqual(
                        entry["value"], expected_value, places=4, msg=stat.name)

        # The source files in Steam's appcache must never be modified.
        self.assertEqual(schema_src.read_bytes(), original_schema_bytes)
        self.assertEqual(ugs_src.read_bytes(), original_ugs_bytes)


if __name__ == "__main__":
    unittest.main()
