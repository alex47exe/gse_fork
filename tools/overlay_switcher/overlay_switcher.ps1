#requires -Version 5.1
<#
.SYNOPSIS
Configure a GSE game folder for a Special K / ReShade / overlay combination.

.DESCRIPTION
Switches the proxy DLL, ReShade plugin/proxy files, ReShade addon file and
configs.overlay.ini keys between the supported combinations. Original managed
files are backed up under "GSE Overlay Switcher\original" inside the game folder
so -Restore can put everything back.

Run with no arguments for an interactive menu, or use -Tool / -Overlay / -Status.
#>
[CmdletBinding()]
param(
    [string]$GameDir = '',
    [string]$SteamApiDir = '',
    [string]$Tool = '',
    [string]$Overlay = '',
    [string]$ProxyDll = '',
    [string]$SpecialKPath = '',
    [string]$ReShadePath = '',
    [string]$AddonPath = '',
    [string]$GameExe = '',
    [switch]$ManualSkif,
    [switch]$Launch,
    [switch]$Status,
    [switch]$Restore,
    [switch]$List,
    [switch]$Interactive
)

$ErrorActionPreference = 'Stop'

$script:GameDir = $GameDir
$script:SteamApiDir = $SteamApiDir
$script:StateDir = ''
$script:OriginalDir = ''
$script:SourcesDir = ''
$script:ManifestPath = ''
$script:ProxyCandidates = @(
    'd3d9.dll', 'dxgi.dll', 'd3d11.dll', 'd3d12.dll', 'd3d10.dll', 'd3d10_1.dll',
    'd3d8.dll', 'ddraw.dll', 'dinput8.dll', 'opengl32.dll', 'version.dll',
    'winmm.dll', 'dsound.dll', 'xinput1_4.dll'
)
$script:ToolNames = @(
    'none',
    'specialk-proxy',
    'specialk-proxy+reshade',
    'skif',
    'skif+reshade',
    'skif+reshade-proxy',
    'reshade-proxy'
)
$script:OverlayNames = @('native', 'addon', 'both')
$script:BinaryKindCache = @{}

function Write-Usage {
    Write-Host @'
GSE overlay switcher

Tool values:
  none                       No Special K or ReShade
  specialk-proxy             Special K local proxy only
  specialk-proxy+reshade     Special K local proxy + ReShade through Special K
  skif                       Special K global injection via SKIF only
  skif+reshade               SKIF global + ReShade through Special K
  skif+reshade-proxy         SKIF global + ReShade local proxy
  reshade-proxy              ReShade local proxy only

Overlay values:
  native                     Native GSE overlay, ReShade addon disabled
  addon                      ReShade addon only (bridge enabled, native renderer off)
  both                       ReShade addon renders while native hook stays loaded

Examples:
  overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Status
  overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Tool skif+reshade -Overlay addon -ProxyDll d3d9.dll
  overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Tool reshade-proxy -Overlay native -ProxyDll d3d9.dll
  overlay_switcher.bat -GameDir "F:\Games\My Game\Binaries\Win64" -Restore

UE4/UE5, Unity and split-folder layouts:
  -GameDir is the folder containing the game executable (proxy DLLs, ReShade64.dll,
  proxy INI and gse_overlay.addon64 go there).
  -SteamApiDir is the folder containing steam_api64.dll and steam_settings\configs.overlay.ini.
  If omitted, it is read from the previous switcher state, auto-detected for common
  Unreal/Unity layouts, or defaults to -GameDir.
  Example:
  overlay_switcher.bat -GameDir "F:\Game\Binaries\Win64" -SteamApiDir "F:\Game\Engine\Binaries\ThirdParty\Steamworks\Steamv157\Win64" -Tool specialk-proxy+reshade -Overlay addon -ProxyDll dxgi.dll

Optional paths:
  -SpecialKPath <SpecialK64.dll or Special K folder>
  -ReShadePath  <ReShade 64-bit DLL or folder containing ReShade64.dll>
  -AddonPath    <gse_overlay.addon64 or folder containing it>
  -ManualSkif   Do not set auto_inject_specialk=1 for SKIF modes
  -Launch       Start the game after applying (from -GameDir)
  -GameExe      Game executable name (needed for -Launch when several .exe files exist)
'@
}

function Write-CombinationList {
    Write-Host ''
    Write-Host 'Supported tool combinations:'
    Write-Host '  none                     no Special K / ReShade'
    Write-Host '  specialk-proxy           Special K local proxy, no ReShade'
    Write-Host '  specialk-proxy+reshade   Special K local proxy + ReShade plugin via Special K'
    Write-Host '  skif                     Special K global via SKIF, no ReShade'
    Write-Host '  skif+reshade             SKIF global + ReShade plugin via Special K'
    Write-Host '  skif+reshade-proxy       SKIF global + ReShade local proxy'
    Write-Host '  reshade-proxy            ReShade local proxy only'
    Write-Host ''
    Write-Host 'Overlay backends: native, addon, both'
    Write-Host 'addon/both require a ReShade-based tool combination (proxy or through Special K).'
    Write-Host ''
}

function Find-DetectedSteamApiDir {
    # 1. Same folder as the game executable (common for many games).
    $gameConfig = Join-Path $script:GameDir 'steam_settings\configs.overlay.ini'
    if (Test-Path -LiteralPath $gameConfig -PathType Leaf) {
        return $script:GameDir
    }

    # 2. Unity: <Game>_Data\Plugins (sometimes with an x86_64 subfolder).
    $dataDirs = @(Get-ChildItem -LiteralPath $script:GameDir -Directory -Filter '*_Data' -ErrorAction SilentlyContinue)
    foreach ($dataDir in $dataDirs) {
        $pluginsDir = Join-Path $dataDir.FullName 'Plugins'
        if (Test-Path -LiteralPath $pluginsDir -PathType Container) {
            $found = Get-ChildItem -LiteralPath $pluginsDir -Recurse -Depth 2 -File -Filter 'steam_api64.dll' -ErrorAction SilentlyContinue | Select-Object -First 1
            if ($found) { return $found.DirectoryName }
        }
    }

    # 3. Unreal Engine: <GameRoot>\Engine\Binaries\ThirdParty\Steamworks\Steamv*\Win64.
    $binariesDir = Split-Path -Parent $script:GameDir
    if ($binariesDir) {
        $projectDir = Split-Path -Parent $binariesDir
        if ($projectDir) {
            $gameRoot = Split-Path -Parent $projectDir
            if ($gameRoot) {
                $steamworksDir = Join-Path $gameRoot 'Engine\Binaries\ThirdParty\Steamworks'
                if (Test-Path -LiteralPath $steamworksDir -PathType Container) {
                    $matches = @(Get-ChildItem -LiteralPath $steamworksDir -Recurse -File -Filter 'steam_api64.dll' -ErrorAction SilentlyContinue)
                    if ($matches.Count -gt 0) {
                        $withConfig = $matches | Where-Object {
                            Test-Path -LiteralPath (Join-Path $_.DirectoryName 'steam_settings\configs.overlay.ini') -PathType Leaf
                        } | Select-Object -First 1
                        if ($withConfig) { return $withConfig.DirectoryName }
                        return $matches[0].DirectoryName
                    }
                }
            }
        }
    }

    # Fallback: if the executable folder itself has steam_api64.dll, use it.
    if (Test-Path -LiteralPath (Join-Path $script:GameDir 'steam_api64.dll') -PathType Leaf) {
        return $script:GameDir
    }
    return ''
}

function Initialize-Paths {
    if ([string]::IsNullOrWhiteSpace($script:GameDir)) {
        throw 'Game folder is required. Pass -GameDir or run interactively.'
    }
    $resolved = Resolve-Path -LiteralPath $script:GameDir -ErrorAction Stop
    $script:GameDir = $resolved.Path.TrimEnd('\', '/')

    $script:StateDir = Join-Path $script:GameDir 'GSE Overlay Switcher'
    $script:OriginalDir = Join-Path $script:StateDir 'original'
    $script:SourcesDir = Join-Path $script:StateDir 'sources'
    $script:ManifestPath = Join-Path $script:StateDir 'backup-manifest.txt'

    if ([string]::IsNullOrWhiteSpace($script:SteamApiDir)) {
        $storedApi = ''
        $currentFile = Join-Path $script:StateDir 'current.txt'
        if (Test-Path -LiteralPath $currentFile -PathType Leaf) {
            foreach ($line in Get-Content -LiteralPath $currentFile) {
                if ($line -match '^SteamApiDir=(.+)$') {
                    $storedApi = $Matches[1].Trim()
                    break
                }
            }
        }
        if ($storedApi -and (Test-Path -LiteralPath $storedApi -PathType Container)) {
            $script:SteamApiDir = (Resolve-Path -LiteralPath $storedApi).Path.TrimEnd('\', '/')
        } else {
            $detectedApi = Find-DetectedSteamApiDir
            if ($detectedApi) {
                $script:SteamApiDir = (Resolve-Path -LiteralPath $detectedApi).Path.TrimEnd('\', '/')
            } else {
                $script:SteamApiDir = $script:GameDir
            }
        }
    } else {
        $resolvedApi = Resolve-Path -LiteralPath $script:SteamApiDir -ErrorAction Stop
        $script:SteamApiDir = $resolvedApi.Path.TrimEnd('\', '/')
    }
}

function Get-RootedPath {
    param([string]$RootTag, [string]$RelativePath)

    $base = $script:GameDir
    if ($RootTag -eq 'steamapi') { $base = $script:SteamApiDir }
    return (Join-Path $base $RelativePath)
}

function Ensure-StateDirs {
    foreach ($dir in @($script:StateDir, $script:OriginalDir, $script:SourcesDir)) {
        if (-not (Test-Path -LiteralPath $dir)) {
            New-Item -ItemType Directory -Path $dir -Force | Out-Null
        }
    }
}

function Get-BinaryKind {
    param([string]$Path)

    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return '' }
    $key = $Path.ToLowerInvariant()
    if ($script:BinaryKindCache.ContainsKey($key)) { return $script:BinaryKindCache[$key] }

    $kind = ''
    try {
        $bytes = [System.IO.File]::ReadAllBytes($Path)
        $text = [System.Text.Encoding]::ASCII.GetString($bytes)
        if ($text.IndexOf('SK_GetDLLRole', [System.StringComparison]::Ordinal) -ge 0 -or
            $text.IndexOf('SK_GetVersionStr', [System.StringComparison]::Ordinal) -ge 0) {
            $kind = 'specialk'
        } elseif ($text.IndexOf('ReShade', [System.StringComparison]::Ordinal) -ge 0) {
            $kind = 'reshade'
        }
    } catch {
        $kind = ''
    }

    $script:BinaryKindCache[$key] = $kind
    return $kind
}

function Find-ExistingAddon {
    foreach ($name in @('gse_overlay.addon64', 'gse_overlay.addon64.disabled')) {
        $p = Join-Path $script:GameDir $name
        if (Test-Path -LiteralPath $p -PathType Leaf) { return $p }
    }
    return ''
}

function Find-GameProxyByKind {
    param([string]$Kind)

    foreach ($name in $script:ProxyCandidates) {
        $p = Join-Path $script:GameDir $name
        if ((Test-Path -LiteralPath $p -PathType Leaf) -and ((Get-BinaryKind $p) -eq $Kind)) {
            return $p
        }
    }
    return ''
}

function Cache-Source {
    param([string]$Path, [string]$CacheName)

    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) {
        throw "Source file not found: $Path"
    }
    Ensure-StateDirs
    $dest = Join-Path $script:SourcesDir $CacheName
    $full = (Resolve-Path -LiteralPath $Path).Path
    if ($full -ine $dest) {
        Copy-Item -LiteralPath $full -Destination $dest -Force
    }
    return $dest
}

function Cache-KnownGameSources {
    # Cache whatever is already in the game folder before any file is replaced/removed.
    $cachedSk = Join-Path $script:SourcesDir 'SpecialK64.dll'
    if (-not (Test-Path -LiteralPath $cachedSk)) {
        $source = ''
        $gameSkDll = Join-Path $script:GameDir 'SpecialK64.dll'
        if ((Test-Path -LiteralPath $gameSkDll -PathType Leaf) -and ((Get-BinaryKind $gameSkDll) -eq 'specialk')) {
            $source = $gameSkDll
        }
        if (-not $source) { $source = Find-GameProxyByKind 'specialk' }
        if ($source) { [void](Cache-Source $source 'SpecialK64.dll') }
    }

    $cachedRs = Join-Path $script:SourcesDir 'ReShade64.dll'
    if (-not (Test-Path -LiteralPath $cachedRs)) {
        $source = ''
        $gameRsDll = Join-Path $script:GameDir 'ReShade64.dll'
        if ((Test-Path -LiteralPath $gameRsDll -PathType Leaf) -and ((Get-BinaryKind $gameRsDll) -eq 'reshade')) {
            $source = $gameRsDll
        }
        if (-not $source) { $source = Find-GameProxyByKind 'reshade' }
        if ($source) { [void](Cache-Source $source 'ReShade64.dll') }
    }

    $cachedAddon = Join-Path $script:SourcesDir 'gse_overlay.addon64'
    if (-not (Test-Path -LiteralPath $cachedAddon)) {
        $gameAddon = Find-ExistingAddon
        if ($gameAddon) { [void](Cache-Source $gameAddon 'gse_overlay.addon64') }
    }
}

function Resolve-SpecialKSource {
    $candidates = @()
    if (-not [string]::IsNullOrWhiteSpace($SpecialKPath)) {
        $p = $SpecialKPath.Trim().Trim('"')
        if (Test-Path -LiteralPath $p -PathType Container) {
            $p = Join-Path $p 'SpecialK64.dll'
        }
        $candidates += $p
    }
    $candidates += (Join-Path $script:SourcesDir 'SpecialK64.dll')
    if ($env:LOCALAPPDATA) {
        $candidates += (Join-Path $env:LOCALAPPDATA 'Programs\Special K\SpecialK64.dll')
    }
    $candidates += (Join-Path $script:GameDir 'SpecialK64.dll')

    foreach ($p in $candidates) {
        if ($p -and (Test-Path -LiteralPath $p -PathType Leaf)) {
            return (Cache-Source $p 'SpecialK64.dll')
        }
    }

    $existing = Find-GameProxyByKind 'specialk'
    if ($existing) { return (Cache-Source $existing 'SpecialK64.dll') }

    throw 'Special K 64-bit DLL not found. Pass -SpecialKPath <SpecialK64.dll or Special K install folder>.'
}

function Resolve-ReShadeSource {
    $candidates = @()
    if (-not [string]::IsNullOrWhiteSpace($ReShadePath)) {
        $p = $ReShadePath.Trim().Trim('"')
        if (Test-Path -LiteralPath $p -PathType Container) {
            $p = Join-Path $p 'ReShade64.dll'
        }
        $candidates += $p
    }
    $candidates += (Join-Path $script:SourcesDir 'ReShade64.dll')
    $candidates += (Join-Path $script:GameDir 'ReShade64.dll')

    foreach ($p in $candidates) {
        if ($p -and (Test-Path -LiteralPath $p -PathType Leaf)) {
            return (Cache-Source $p 'ReShade64.dll')
        }
    }

    $existing = Find-GameProxyByKind 'reshade'
    if ($existing) { return (Cache-Source $existing 'ReShade64.dll') }

    throw 'ReShade 64-bit DLL not found. Pass -ReShadePath <ReShade DLL or folder containing ReShade64.dll>.'
}

function Resolve-AddonSource {
    $candidates = @()
    if (-not [string]::IsNullOrWhiteSpace($AddonPath)) {
        $p = $AddonPath.Trim().Trim('"')
        if (Test-Path -LiteralPath $p -PathType Container) {
            $p = Join-Path $p 'gse_overlay.addon64'
        }
        $candidates += $p
    }
    $candidates += (Join-Path $script:SourcesDir 'gse_overlay.addon64')
    $candidates += (Join-Path $script:GameDir 'gse_overlay.addon64')
    $candidates += (Join-Path $script:GameDir 'gse_overlay.addon64.disabled')

    foreach ($p in $candidates) {
        if ($p -and (Test-Path -LiteralPath $p -PathType Leaf)) {
            return (Cache-Source $p 'gse_overlay.addon64')
        }
    }

    throw 'ReShade addon not found. Copy gse_overlay.addon64 into the game folder or pass -AddonPath.'
}

function Resolve-ProxyDllName {
    param([string]$RequestedName, [switch]$AllowEmpty)

    if (-not [string]::IsNullOrWhiteSpace($RequestedName)) {
        $name = [System.IO.Path]::GetFileName($RequestedName.Trim().Trim('"'))
        if (-not $name.ToLowerInvariant().EndsWith('.dll')) { $name += '.dll' }
        return $name
    }

    $stateProxy = Join-Path $script:StateDir 'current-proxy.txt'
    if (Test-Path -LiteralPath $stateProxy -PathType Leaf) {
        $name = (Get-Content -LiteralPath $stateProxy -TotalCount 1).Trim()
        if ($name) { return $name }
    }

    $found = @()
    foreach ($name in $script:ProxyCandidates) {
        $p = Join-Path $script:GameDir $name
        if (Test-Path -LiteralPath $p -PathType Leaf) {
            $kind = Get-BinaryKind $p
            if ($kind -eq 'specialk' -or $kind -eq 'reshade') { $found += $name }
        }
    }
    if ($found.Count -eq 1) { return $found[0] }
    if ($found.Count -gt 1) {
        throw ("Multiple proxy DLLs found ({0}). Pass -ProxyDll to choose one." -f ($found -join ', '))
    }
    if ($AllowEmpty) { return '' }
    throw 'No existing Special K/ReShade proxy found. Pass -ProxyDll (for example d3d9.dll for DX9 or dxgi.dll/d3d11.dll for DX10/11/12).'
}

function Get-Manifest {
    $map = @{}
    if (-not (Test-Path -LiteralPath $script:ManifestPath -PathType Leaf)) { return $map }
    foreach ($line in [System.IO.File]::ReadAllLines($script:ManifestPath)) {
        $parts3 = $line -split '\|', 3
        $root = ''
        $flag = ''
        $rel = ''
        $legacy = $false
        if ($parts3.Count -eq 3 -and ($parts3[0] -eq 'game' -or $parts3[0] -eq 'steamapi')) {
            $root = $parts3[0]
            $flag = $parts3[1]
            $rel = $parts3[2]
        } else {
            $parts2 = $line -split '\|', 2
            if ($parts2.Count -eq 2) {
                $root = 'game'
                $flag = $parts2[0]
                $rel = $parts2[1]
                $legacy = $true
            }
        }
        if ($root -and $rel) {
            $key = "$root|$rel"
            $map[$key] = @{
                Root = $root
                Path = $rel
                Existed = ($flag -eq '1')
                Legacy = $legacy
            }
        }
    }
    return $map
}

function Backup-OriginalOnce {
    param([string]$RelativePath, [string]$Root = 'game')

    Ensure-StateDirs
    $rel = $RelativePath.TrimStart('\', '/') -replace '/', '\'
    $rootTag = $Root.ToLowerInvariant()
    if ($rootTag -ne 'game' -and $rootTag -ne 'steamapi') {
        throw "Invalid backup root '$Root'."
    }
    $key = "$rootTag|$rel"
    $manifest = Get-Manifest
    if ($manifest.ContainsKey($key)) { return }

    $src = Get-RootedPath $rootTag $rel
    $existed = Test-Path -LiteralPath $src -PathType Leaf
    if ($existed) {
        $dest = Join-Path (Join-Path $script:OriginalDir $rootTag) $rel
        $destDir = Split-Path -Parent $dest
        if (-not (Test-Path -LiteralPath $destDir)) {
            New-Item -ItemType Directory -Path $destDir -Force | Out-Null
        }
        Copy-Item -LiteralPath $src -Destination $dest -Force
    }

    $flag = '0'
    if ($existed) { $flag = '1' }
    Add-Content -LiteralPath $script:ManifestPath -Value ("{0}|{1}|{2}" -f $rootTag, $flag, $rel) -Encoding ASCII
}

function Get-TextFileInfo {
    param([string]$Path)

    $bytes = [System.IO.File]::ReadAllBytes($Path)
    if ($bytes.Length -ge 2 -and $bytes[0] -eq 0xFF -and $bytes[1] -eq 0xFE) {
        return @{
            Encoding = New-Object System.Text.UnicodeEncoding($false, $true)
            Text = [System.IO.File]::ReadAllText($Path, [System.Text.Encoding]::Unicode)
        }
    }
    if ($bytes.Length -ge 2 -and $bytes[0] -eq 0xFE -and $bytes[1] -eq 0xFF) {
        return @{
            Encoding = New-Object System.Text.UnicodeEncoding($true, $true)
            Text = [System.IO.File]::ReadAllText($Path, [System.Text.Encoding]::BigEndianUnicode)
        }
    }
    if ($bytes.Length -ge 3 -and $bytes[0] -eq 0xEF -and $bytes[1] -eq 0xBB -and $bytes[2] -eq 0xBF) {
        return @{
            Encoding = New-Object System.Text.UTF8Encoding($true)
            Text = [System.IO.File]::ReadAllText($Path, [System.Text.Encoding]::UTF8)
        }
    }
    return @{
        Encoding = New-Object System.Text.UTF8Encoding($false)
        Text = [System.IO.File]::ReadAllText($Path, (New-Object System.Text.UTF8Encoding($false)))
    }
}

function Write-TextFileWithEncoding {
    param([string]$Path, [string]$Text, [System.Text.Encoding]$Encoding)

    $parent = Split-Path -Parent $Path
    if ($parent -and -not (Test-Path -LiteralPath $parent)) {
        New-Item -ItemType Directory -Path $parent -Force | Out-Null
    }
    $bytes = $Encoding.GetBytes($Text)
    $preamble = $Encoding.GetPreamble()
    if ($preamble.Length -gt 0) {
        $all = New-Object byte[] ($preamble.Length + $bytes.Length)
        [System.Buffer]::BlockCopy($preamble, 0, $all, 0, $preamble.Length)
        [System.Buffer]::BlockCopy($bytes, 0, $all, $preamble.Length, $bytes.Length)
        [System.IO.File]::WriteAllBytes($Path, $all)
    } else {
        [System.IO.File]::WriteAllBytes($Path, $bytes)
    }
}

function ConvertTextToLines {
    param([string]$Text)

    $endsWithNewline = $Text.EndsWith("`n")
    $raw = @()
    if ($Text.Length -gt 0) { $raw = $Text -split "`r?`n" }
    if ($endsWithNewline -and $raw.Count -gt 0 -and $raw[$raw.Count - 1] -eq '') {
        if ($raw.Count -eq 1) {
            $raw = @()
        } else {
            $raw = $raw[0..($raw.Count - 2)]
        }
    }
    $lines = New-Object 'System.Collections.Generic.List[string]'
    foreach ($line in $raw) { [void]$lines.Add($line) }
    return @{ Lines = $lines; EndsWithNewline = $endsWithNewline }
}

function Write-IniLines {
    param([string]$Path, $Lines, [bool]$EndsWithNewline, [string]$NewLine, [System.Text.Encoding]$Encoding)

    $out = ($Lines -join $NewLine)
    if ($EndsWithNewline) { $out += $NewLine }
    Write-TextFileWithEncoding -Path $Path -Text $out -Encoding $Encoding
}

function Set-IniValue {
    param(
        [string]$Path,
        [string]$Section,
        [string]$Key,
        [string]$Value,
        [switch]$CreateIfMissing,
        [string]$CreateEncoding = 'utf8'
    )

    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) {
        if (-not $CreateIfMissing) { return }
        $nl = "`r`n"
        $text = "[$Section]$nl$Key=$Value$nl"
        if ($CreateEncoding -eq 'utf16le') {
            $enc = New-Object System.Text.UnicodeEncoding($false, $true)
            Write-TextFileWithEncoding -Path $Path -Text $text -Encoding $enc
        } else {
            $enc = New-Object System.Text.UTF8Encoding($false)
            Write-TextFileWithEncoding -Path $Path -Text $text -Encoding $enc
        }
        return
    }

    $info = Get-TextFileInfo $Path
    $nl = "`n"
    if ($info.Text.Contains("`r`n")) { $nl = "`r`n" }
    $lineInfo = ConvertTextToLines $info.Text
    $lines = $lineInfo.Lines

    $secStart = -1
    for ($i = 0; $i -lt $lines.Count; $i++) {
        if ($lines[$i].Trim() -ieq "[$Section]") { $secStart = $i; break }
    }
    if ($secStart -lt 0) {
        if ($lines.Count -gt 0 -and $lines[$lines.Count - 1].Trim() -ne '') { [void]$lines.Add('') }
        [void]$lines.Add("[$Section]")
        [void]$lines.Add("$Key=$Value")
        Write-IniLines -Path $Path -Lines $lines -EndsWithNewline $lineInfo.EndsWithNewline -NewLine $nl -Encoding $info.Encoding
        return
    }

    $secEnd = $lines.Count
    for ($i = $secStart + 1; $i -lt $lines.Count; $i++) {
        if ($lines[$i].Trim() -match '^\[.*\]$') { $secEnd = $i; break }
    }

    $keyPattern = '^\s*' + [regex]::Escape($Key) + '\s*='
    $keyIdx = -1
    for ($i = $secStart + 1; $i -lt $secEnd; $i++) {
        if ($lines[$i] -match $keyPattern) { $keyIdx = $i; break }
    }
    if ($keyIdx -ge 0) {
        $lines[$keyIdx] = "$Key=$Value"
    } else {
        $insertAt = $secEnd
        while ($insertAt -gt ($secStart + 1) -and $lines[$insertAt - 1].Trim() -eq '') { $insertAt-- }
        $lines.Insert($insertAt, "$Key=$Value")
    }

    Write-IniLines -Path $Path -Lines $lines -EndsWithNewline $lineInfo.EndsWithNewline -NewLine $nl -Encoding $info.Encoding
}

function Get-IniValue {
    param([string]$Path, [string]$Section, [string]$Key)

    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return '' }
    $info = Get-TextFileInfo $Path
    $lineInfo = ConvertTextToLines $info.Text
    $lines = $lineInfo.Lines

    $secStart = -1
    for ($i = 0; $i -lt $lines.Count; $i++) {
        if ($lines[$i].Trim() -ieq "[$Section]") { $secStart = $i; break }
    }
    if ($secStart -lt 0) { return '' }

    $keyPattern = '^\s*' + [regex]::Escape($Key) + '\s*=(.*)$'
    for ($i = $secStart + 1; $i -lt $lines.Count; $i++) {
        if ($lines[$i].Trim() -match '^\[.*\]$') { break }
        $m = [regex]::Match($lines[$i], $keyPattern)
        if ($m.Success) { return $m.Groups[1].Value.Trim() }
    }
    return ''
}

function Remove-IniSectionIfReShadeImport {
    param([string]$Path)

    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return $false }
    $info = Get-TextFileInfo $Path
    if ($info.Text -notmatch '(?im)^\s*\[Import\.ReShade64\]\s*$') { return $false }

    $lineInfo = ConvertTextToLines $info.Text
    $lines = $lineInfo.Lines

    $secStart = -1
    for ($i = 0; $i -lt $lines.Count; $i++) {
        if ($lines[$i].Trim() -ieq '[Import.ReShade64]') { $secStart = $i; break }
    }
    if ($secStart -lt 0) { return $false }

    $secEnd = $lines.Count
    for ($i = $secStart + 1; $i -lt $lines.Count; $i++) {
        if ($lines[$i].Trim() -match '^\[.*\]$') { $secEnd = $i; break }
    }

    $filename = ''
    for ($i = $secStart + 1; $i -lt $secEnd; $i++) {
        $m = [regex]::Match($lines[$i], '^\s*Filename\s*=\s*(.*)$', [System.Text.RegularExpressions.RegexOptions]::IgnoreCase)
        if ($m.Success) { $filename = $m.Groups[1].Value.Trim(); break }
    }
    if ($filename -and $filename -ine 'ReShade64.dll') { return $false }

    $removeEnd = $secEnd
    for ($i = $secStart; $i -lt $removeEnd; $i++) {
        $lines.RemoveAt($secStart)
    }

    $nl = "`n"
    if ($info.Text.Contains("`r`n")) { $nl = "`r`n" }
    Write-IniLines -Path $Path -Lines $lines -EndsWithNewline $lineInfo.EndsWithNewline -NewLine $nl -Encoding $info.Encoding
    return $true
}

function Set-GameIniValue {
    param([string]$RelativePath, [string]$Section, [string]$Key, [string]$Value, [switch]$CreateIfMissing, [string]$CreateEncoding = 'utf8', [string]$Root = 'game')

    $full = Get-RootedPath $Root $RelativePath
    if (Test-Path -LiteralPath $full -PathType Leaf) {
        Backup-OriginalOnce -RelativePath $RelativePath -Root $Root
    } elseif ($CreateIfMissing) {
        Backup-OriginalOnce -RelativePath $RelativePath -Root $Root
    } else {
        return
    }
    Set-IniValue -Path $full -Section $Section -Key $Key -Value $Value -CreateIfMissing:$CreateIfMissing -CreateEncoding $CreateEncoding
}

function Install-GameFile {
    param([string]$SourcePath, [string]$RelativePath)

    Backup-OriginalOnce $RelativePath
    $dest = Join-Path $script:GameDir $RelativePath
    $destDir = Split-Path -Parent $dest
    if ($destDir -and -not (Test-Path -LiteralPath $destDir)) {
        New-Item -ItemType Directory -Path $destDir -Force | Out-Null
    }
    Copy-Item -LiteralPath $SourcePath -Destination $dest -Force
}

function Remove-GameFileIfExists {
    param([string]$RelativePath)

    $full = Join-Path $script:GameDir $RelativePath
    if (Test-Path -LiteralPath $full -PathType Leaf) {
        Backup-OriginalOnce $RelativePath
        Remove-Item -LiteralPath $full -Force
    }
}

function Write-CurrentState {
    param([string]$ToolName, [string]$OverlayName, [string]$ProxyName, [int]$AutoInject)

    Ensure-StateDirs
    Set-Content -LiteralPath (Join-Path $script:StateDir 'current-proxy.txt') -Value $ProxyName -Encoding ASCII
    $lines = @(
        "Tool=$ToolName",
        "Overlay=$OverlayName",
        "ProxyDll=$ProxyName",
        "AutoInject=$AutoInject",
        "SteamApiDir=$($script:SteamApiDir)",
        "Updated=$(Get-Date -Format o)"
    )
    Set-Content -LiteralPath (Join-Path $script:StateDir 'current.txt') -Value $lines -Encoding UTF8
}

function Resolve-GameExecutable {
    if (-not [string]::IsNullOrWhiteSpace($GameExe)) {
        $p = $GameExe.Trim().Trim('"')
        if (-not [System.IO.Path]::IsPathRooted($p)) { $p = Join-Path $script:GameDir $p }
        if (-not (Test-Path -LiteralPath $p -PathType Leaf)) {
            throw "Game executable not found: $p"
        }
        return (Resolve-Path -LiteralPath $p).Path
    }

    $exes = @(Get-ChildItem -LiteralPath $script:GameDir -Filter '*.exe' -File | Sort-Object Length -Descending)
    if ($exes.Count -eq 1) { return $exes[0].FullName }
    if ($exes.Count -eq 0) { throw 'No .exe found in the game folder. Pass -GameExe.' }
    throw ('Multiple .exe files found ({0}). Pass -GameExe.' -f (($exes | ForEach-Object { $_.Name }) -join ', '))
}

function Invoke-Apply {
    param([string]$ToolName, [string]$OverlayName, [string]$RequestedProxyDll, [bool]$ManualSkifMode, [bool]$LaunchGame)

    $tool = $ToolName.Trim().ToLowerInvariant()
    $ov = $OverlayName.Trim().ToLowerInvariant()
    if ($script:ToolNames -notcontains $tool) { throw "Unknown tool '$ToolName'. Use -List to see valid values." }
    if ($script:OverlayNames -notcontains $ov) { throw "Unknown overlay '$OverlayName'. Use -List to see valid values." }

    $usesSpecialKProxy = @('specialk-proxy', 'specialk-proxy+reshade') -contains $tool
    $usesSkif = @('skif', 'skif+reshade', 'skif+reshade-proxy') -contains $tool
    $usesReShadePlugin = @('specialk-proxy+reshade', 'skif+reshade') -contains $tool
    $usesReShadeProxy = @('reshade-proxy', 'skif+reshade-proxy') -contains $tool
    $usesReShade = ($usesReShadePlugin -or $usesReShadeProxy)

    if (($ov -eq 'addon' -or $ov -eq 'both') -and -not $usesReShade) {
        throw "Overlay '$OverlayName' needs a ReShade-based tool combination; '$ToolName' has no ReShade. Use -Overlay native or pick a ReShade combination."
    }

    $configRel = 'steam_settings\configs.overlay.ini'
    $configPath = Get-RootedPath 'steamapi' $configRel
    if (-not (Test-Path -LiteralPath $configPath -PathType Leaf)) {
        $hint = "Missing $configRel under '$($script:SteamApiDir)'. Generate/copy the GSE steam_settings folder next to steam_api64.dll first."
        if ($script:SteamApiDir -ieq $script:GameDir) {
            $hint += ' If steam_api64.dll/steam_settings are in a different folder (common for UE4/UE5 games), pass -SteamApiDir.'
        }
        throw $hint
    }

    $needsLocalProxy = ($usesSpecialKProxy -or $usesReShadeProxy)
    $proxyName = Resolve-ProxyDllName -RequestedName $RequestedProxyDll -AllowEmpty:(-not $needsLocalProxy)

    # Cache anything already present before replacing/removing files.
    Ensure-StateDirs
    Cache-KnownGameSources

    $skSource = ''
    $rsSource = ''
    $addonSource = ''

    if ($usesSpecialKProxy) { $skSource = Resolve-SpecialKSource }
    if ($usesReShade) { $rsSource = Resolve-ReShadeSource }
    if ($ov -ne 'native') { $addonSource = Resolve-AddonSource }

    # Back up every file this tool may touch.
    if ($proxyName) { Backup-OriginalOnce $proxyName }
    Backup-OriginalOnce 'ReShade64.dll'
    Backup-OriginalOnce 'gse_overlay.addon64'
    Backup-OriginalOnce -RelativePath $configRel -Root 'steamapi'

    # Drop a previous managed proxy if the proxy DLL name changed.
    $oldProxyFile = Join-Path $script:StateDir 'current-proxy.txt'
    if (Test-Path -LiteralPath $oldProxyFile -PathType Leaf) {
        $oldProxy = (Get-Content -LiteralPath $oldProxyFile -TotalCount 1).Trim()
        if ($oldProxy -and ($oldProxy -ine $proxyName)) {
            $oldPath = Join-Path $script:GameDir $oldProxy
            if (Test-Path -LiteralPath $oldPath -PathType Leaf) {
                $oldKind = Get-BinaryKind $oldPath
                if ($oldKind -eq 'specialk' -or $oldKind -eq 'reshade') {
                    Backup-OriginalOnce $oldProxy
                    Remove-Item -LiteralPath $oldPath -Force
                }
            }
        }
    }

    # Proxy DLL slot.
    if ($usesSpecialKProxy) {
        Install-GameFile $skSource $proxyName
    } elseif ($usesReShadeProxy) {
        Install-GameFile $rsSource $proxyName
    } elseif ($proxyName) {
        Remove-GameFileIfExists $proxyName
    }

    # ReShade64.dll slot (Special K plugin or shared ReShade binary).
    if ($usesReShade) {
        Install-GameFile $rsSource 'ReShade64.dll'
    } else {
        Remove-GameFileIfExists 'ReShade64.dll'
    }

    # Special K local proxy reads <proxy-name>.ini for the ReShade import.
    $proxyBase = [System.IO.Path]::GetFileNameWithoutExtension($proxyName)
    $proxyIniRel = "$proxyBase.ini"
    $proxyIniPath = Join-Path $script:GameDir $proxyIniRel

    if ($usesSpecialKProxy -and $usesReShadePlugin) {
        Backup-OriginalOnce $proxyIniRel
        $createEnc = 'utf16le'
        if (Test-Path -LiteralPath $proxyIniPath -PathType Leaf) { $createEnc = 'existing' }
        if ($createEnc -eq 'existing') {
            # existing file encoding is preserved by Set-IniValue
            Set-IniValue -Path $proxyIniPath -Section 'Import.ReShade64' -Key 'Architecture' -Value 'x64' -CreateIfMissing
            Set-IniValue -Path $proxyIniPath -Section 'Import.ReShade64' -Key 'Filename' -Value 'ReShade64.dll' -CreateIfMissing
            Set-IniValue -Path $proxyIniPath -Section 'Import.ReShade64' -Key 'Role' -Value 'ThirdParty' -CreateIfMissing
            Set-IniValue -Path $proxyIniPath -Section 'Import.ReShade64' -Key 'When' -Value 'Lazy' -CreateIfMissing
        } else {
            $nl = "`r`n"
            $text = "[Import.ReShade64]$nl" +
                    "Architecture=x64$nl" +
                    "Filename=ReShade64.dll$nl" +
                    "Role=ThirdParty$nl" +
                    "When=Lazy$nl"
            Write-TextFileWithEncoding -Path $proxyIniPath -Text $text -Encoding (New-Object System.Text.UnicodeEncoding($false, $true))
        }
    } elseif ($usesSpecialKProxy) {
        if (Test-Path -LiteralPath $proxyIniPath -PathType Leaf) {
            Backup-OriginalOnce $proxyIniRel
            [void](Remove-IniSectionIfReShadeImport $proxyIniPath)
        }
    }

    # ReShade addon file.
    if ($ov -eq 'native') {
        Remove-GameFileIfExists 'gse_overlay.addon64'
    } else {
        Install-GameFile $addonSource 'gse_overlay.addon64'
    }

    # overlay config
    $overlayEnabled = '1'
    $bridgeEnabled = '0'
    if ($ov -eq 'addon') {
        $overlayEnabled = '0'
        $bridgeEnabled = '1'
    } elseif ($ov -eq 'both') {
        $overlayEnabled = '1'
        $bridgeEnabled = '1'
    }

    $autoInject = 0
    if ($usesSkif -and -not $ManualSkifMode) { $autoInject = 1 }

    Set-GameIniValue $configRel 'overlay::general' 'enable_experimental_overlay' $overlayEnabled -Root 'steamapi'
    Set-GameIniValue $configRel 'overlay::reshade' 'enable_experimental_bridge' $bridgeEnabled -Root 'steamapi'
    Set-GameIniValue $configRel 'overlay::specialk' 'auto_inject_specialk' ([string]$autoInject) -Root 'steamapi'

    if ($usesSkif -and -not [string]::IsNullOrWhiteSpace($SpecialKPath)) {
        $skDir = $SpecialKPath.Trim().Trim('"')
        if (Test-Path -LiteralPath $skDir -PathType Leaf) { $skDir = Split-Path -Parent $skDir }
        if (Test-Path -LiteralPath (Join-Path $skDir 'SKIF.exe') -PathType Leaf) {
            Set-GameIniValue $configRel 'overlay::specialk' 'specialk_install_path' $skDir -Root 'steamapi'
        }
    }

    Write-CurrentState -ToolName $tool -OverlayName $ov -ProxyName $proxyName -AutoInject $autoInject

    Write-Host ''
    Write-Host "Applied configuration in $($script:GameDir)"
    if ($script:SteamApiDir -ine $script:GameDir) {
        Write-Host ("  Steam API folder: {0}" -f $script:SteamApiDir)
    }
    Write-Host ("  Tool:             {0}" -f $tool)
    Write-Host ("  Overlay:          {0} (enable_experimental_overlay={1}, enable_experimental_bridge={2})" -f $ov, $overlayEnabled, $bridgeEnabled)
    Write-Host ("  Proxy DLL:        {0}" -f $(if ($proxyName) { $proxyName } else { '(none)' }))
    if ($usesSkif) {
        Write-Host ("  SKIF auto-start:  {0}" -f $(if ($autoInject -eq 1) { 'enabled' } else { 'manual - start SKIF yourself' }))
    }
    if ($usesReShade) {
        Write-Host ("  ReShade mode:     {0}" -f $(if ($usesReShadeProxy) { 'local proxy' } else { 'through Special K (ReShade64.dll)' }))
    }
    Write-Host ("  Addon file:       {0}" -f $(if ($ov -eq 'native') { 'disabled/removed' } else { 'enabled (gse_overlay.addon64)' }))
    Write-Host ''
    Write-Host "Original files are backed up in '$($script:StateDir)'. Run with -Restore to undo."
    Write-Host 'Start the game, then press Shift+Tab to open the overlay.'

    if ($LaunchGame) {
        $exe = Resolve-GameExecutable
        Write-Host "Launching $exe ..."
        Start-Process -FilePath $exe -WorkingDirectory $script:GameDir
    }
}

function Write-Status {
    Write-Host "Game folder (exe/proxy): $($script:GameDir)"
    Write-Host "Steam API folder:        $($script:SteamApiDir)"
    $apiDll = Join-Path $script:SteamApiDir 'steam_api64.dll'
    Write-Host ("steam_api64.dll: {0}" -f $(if (Test-Path -LiteralPath $apiDll -PathType Leaf) { 'present' } else { 'absent' }))

    $configRel = 'steam_settings\configs.overlay.ini'
    $configPath = Get-RootedPath 'steamapi' $configRel
    if (Test-Path -LiteralPath $configPath -PathType Leaf) {
        Write-Host ("configs.overlay.ini: overlay={0}, bridge={1}, auto_inject_specialk={2}" -f `
            (Get-IniValue $configPath 'overlay::general' 'enable_experimental_overlay'), `
            (Get-IniValue $configPath 'overlay::reshade' 'enable_experimental_bridge'), `
            (Get-IniValue $configPath 'overlay::specialk' 'auto_inject_specialk'))
    } else {
        Write-Host ("configs.overlay.ini: MISSING ({0})" -f $configPath)
    }

    $proxies = @()
    foreach ($name in $script:ProxyCandidates) {
        $p = Join-Path $script:GameDir $name
        if (Test-Path -LiteralPath $p -PathType Leaf) {
            $kind = Get-BinaryKind $p
            if ($kind) { $proxies += ("{0} ({1} proxy)" -f $name, $kind) }
        }
    }
    if ($proxies.Count -eq 0) {
        Write-Host 'Proxy DLL: none detected'
    } else {
        Write-Host ("Proxy DLL: {0}" -f ($proxies -join ', '))
    }

    $rsDll = Join-Path $script:GameDir 'ReShade64.dll'
    Write-Host ("ReShade64.dll: {0}" -f $(if (Test-Path -LiteralPath $rsDll -PathType Leaf) { 'present' } else { 'absent' }))
    $addon = Join-Path $script:GameDir 'gse_overlay.addon64'
    Write-Host ("gse_overlay.addon64: {0}" -f $(if (Test-Path -LiteralPath $addon -PathType Leaf) { 'present' } else { 'absent' }))

    $currentFile = Join-Path $script:StateDir 'current.txt'
    if (Test-Path -LiteralPath $currentFile -PathType Leaf) {
        Write-Host 'Last switcher run:'
        foreach ($line in Get-Content -LiteralPath $currentFile) { Write-Host ("  {0}" -f $line) }
    }
    if (Test-Path -LiteralPath $script:StateDir -PathType Container) {
        Write-Host "Backup/source cache: $($script:StateDir)"
    }
}

function Restore-OriginalFiles {
    if (-not (Test-Path -LiteralPath $script:StateDir -PathType Container)) {
        Write-Host 'No switcher backup found; nothing to restore.'
        return
    }

    $manifest = Get-Manifest
    foreach ($entry in $manifest.Values) {
        $rel = $entry.Path
        $root = $entry.Root
        $target = Get-RootedPath $root $rel
        if ($entry.Existed) {
            if ($entry.Legacy) {
                $source = Join-Path $script:OriginalDir $rel
            } else {
                $source = Join-Path (Join-Path $script:OriginalDir $root) $rel
            }
            if (Test-Path -LiteralPath $source -PathType Leaf) {
                $targetDir = Split-Path -Parent $target
                if ($targetDir -and -not (Test-Path -LiteralPath $targetDir)) {
                    New-Item -ItemType Directory -Path $targetDir -Force | Out-Null
                }
                Copy-Item -LiteralPath $source -Destination $target -Force
                Write-Host ("Restored {0} ({1})" -f $rel, $root)
            }
        } else {
            if (Test-Path -LiteralPath $target -PathType Leaf) {
                Remove-Item -LiteralPath $target -Force
                Write-Host ("Removed  {0} ({1})" -f $rel, $root)
            }
        }
    }

    Remove-Item -LiteralPath $script:StateDir -Recurse -Force
    Write-Host 'Restored the original game files and removed the switcher backup folder.'
}

function Start-Interactive {
    $script:GameDir = $GameDir
    $script:SteamApiDir = $SteamApiDir
    if ([string]::IsNullOrWhiteSpace($script:GameDir)) {
        $defaultDir = (Get-Location).Path
        if (-not (Test-Path -LiteralPath (Join-Path $defaultDir 'steam_settings')) -and
            -not (Test-Path -LiteralPath (Join-Path $defaultDir 'steam_api64.dll'))) {
            $defaultDir = ''
        }
        $prompt = 'Game folder (contains the game executable; proxy DLLs/ReShade/addon go here)'
        if ($defaultDir) { $prompt += " [$defaultDir]" }
        $ans = Read-Host $prompt
        if ([string]::IsNullOrWhiteSpace($ans)) { $ans = $defaultDir }
        if ([string]::IsNullOrWhiteSpace($ans)) { Write-Host 'Cancelled.'; return }
        $script:GameDir = $ans
    }

    $configInGame = Join-Path $script:GameDir 'steam_settings\configs.overlay.ini'
    $hasStoredApi = Test-Path -LiteralPath (Join-Path (Join-Path $script:GameDir 'GSE Overlay Switcher') 'current.txt') -PathType Leaf
    if (-not (Test-Path -LiteralPath $configInGame -PathType Leaf) -and
        [string]::IsNullOrWhiteSpace($script:SteamApiDir) -and -not $hasStoredApi) {
        $apiDefault = Find-DetectedSteamApiDir
        if (-not $apiDefault -and (Test-Path -LiteralPath (Join-Path $script:GameDir 'steam_api64.dll') -PathType Leaf)) {
            $apiDefault = $script:GameDir
        }
        $apiPrompt = 'Steam API folder (contains steam_api64.dll and steam_settings; blank = auto/same)'
        if ($apiDefault) { $apiPrompt += " [$apiDefault]" }
        $apiAns = Read-Host $apiPrompt
        if ([string]::IsNullOrWhiteSpace($apiAns)) { $apiAns = $apiDefault }
        if (-not [string]::IsNullOrWhiteSpace($apiAns)) { $script:SteamApiDir = $apiAns }
    }

    Initialize-Paths

    while ($true) {
        Write-Host ''
        Write-Status
        Write-Host ''
        Write-Host 'Select a tool combination:'
        Write-Host '  1) none                     no Special K / ReShade'
        Write-Host '  2) specialk-proxy           Special K local proxy'
        Write-Host '  3) specialk-proxy+reshade   Special K local proxy + ReShade through Special K'
        Write-Host '  4) skif                     Special K global via SKIF'
        Write-Host '  5) skif+reshade             SKIF global + ReShade through Special K'
        Write-Host '  6) skif+reshade-proxy       SKIF global + ReShade proxy'
        Write-Host '  7) reshade-proxy            ReShade local proxy'
        Write-Host '  R) restore original files'
        Write-Host '  Q) quit'
        $choice = (Read-Host 'Choice').Trim()
        if ($choice -ieq 'q' -or $choice -ieq 'quit') { return }
        if ($choice -ieq 'r') {
            Restore-OriginalFiles
            return
        }
        $toolMap = @{
            '1' = 'none'
            '2' = 'specialk-proxy'
            '3' = 'specialk-proxy+reshade'
            '4' = 'skif'
            '5' = 'skif+reshade'
            '6' = 'skif+reshade-proxy'
            '7' = 'reshade-proxy'
        }
        if (-not $toolMap.ContainsKey($choice)) { Write-Host 'Invalid choice.'; continue }
        $toolChoice = $toolMap[$choice]

        Write-Host ''
        Write-Host 'Select overlay backend:'
        Write-Host '  1) native   native overlay only (addon disabled)'
        Write-Host '  2) addon    ReShade addon only (bridge on, native renderer off)'
        Write-Host '  3) both     ReShade addon renders, native hook stays loaded'
        $ovChoice = (Read-Host 'Overlay choice [1]').Trim()
        if ([string]::IsNullOrWhiteSpace($ovChoice)) { $ovChoice = '1' }
        $ovMap = @{ '1' = 'native'; '2' = 'addon'; '3' = 'both' }
        if (-not $ovMap.ContainsKey($ovChoice)) { Write-Host 'Invalid choice.'; continue }
        $overlayChoice = $ovMap[$ovChoice]

        if (($overlayChoice -eq 'addon' -or $overlayChoice -eq 'both') -and
            @('specialk-proxy', 'skif', 'none') -contains $toolChoice) {
            Write-Host 'That overlay needs ReShade. Choose a ReShade-based tool combination.'
            continue
        }

        $proxyPrompt = 'Proxy DLL name (for example d3d9.dll or dxgi.dll; blank = auto-detect)'
        $proxyChoice = (Read-Host $proxyPrompt).Trim()

        $launchAns = (Read-Host 'Launch game after applying? [y/N]').Trim()
        $doLaunch = ($launchAns -ieq 'y' -or $launchAns -ieq 'yes')

        $manualSkif = $false
        if ($toolChoice -like 'skif*') {
            $autoAns = (Read-Host 'Let the emulator start SKIF automatically? [Y/n]').Trim()
            if ($autoAns -ieq 'n' -or $autoAns -ieq 'no') { $manualSkif = $true }
        }

        try {
            Invoke-Apply -ToolName $toolChoice -OverlayName $overlayChoice -RequestedProxyDll $proxyChoice -ManualSkifMode $manualSkif -LaunchGame $doLaunch
        } catch {
            Write-Host ("ERROR: {0}" -f $_.Exception.Message)
        }
        return
    }
}

$script:GameDir = $GameDir

if ($List) {
    Write-CombinationList
    return
}

if ($Restore) {
    if ([string]::IsNullOrWhiteSpace($script:GameDir)) {
        if (Test-Path -LiteralPath (Join-Path (Get-Location).Path 'steam_settings')) {
            $script:GameDir = (Get-Location).Path
        }
    }
    if ([string]::IsNullOrWhiteSpace($script:GameDir)) {
        Write-Host 'Game folder is required. Pass -GameDir.'
        exit 1
    }
    Initialize-Paths
    Restore-OriginalFiles
    return
}

if ($Status) {
    if ([string]::IsNullOrWhiteSpace($script:GameDir)) {
        if (Test-Path -LiteralPath (Join-Path (Get-Location).Path 'steam_settings')) {
            $script:GameDir = (Get-Location).Path
        }
    }
    if ([string]::IsNullOrWhiteSpace($script:GameDir)) {
        Write-Host 'Game folder is required. Pass -GameDir.'
        exit 1
    }
    Initialize-Paths
    Write-Status
    return
}

if ($Interactive -or ([string]::IsNullOrWhiteSpace($Tool) -and [string]::IsNullOrWhiteSpace($Overlay))) {
    if (-not $Interactive -and [string]::IsNullOrWhiteSpace($script:GameDir)) {
        Write-Usage
        return
    }
    Start-Interactive
    return
}

if ([string]::IsNullOrWhiteSpace($script:GameDir)) {
    if (Test-Path -LiteralPath (Join-Path (Get-Location).Path 'steam_settings')) {
        $script:GameDir = (Get-Location).Path
    }
}
if ([string]::IsNullOrWhiteSpace($script:GameDir)) {
    Write-Host 'Game folder is required. Pass -GameDir.'
    Write-Usage
    exit 1
}
if ([string]::IsNullOrWhiteSpace($Overlay)) { $Overlay = 'native' }

Initialize-Paths
try {
    Invoke-Apply -ToolName $Tool -OverlayName $Overlay -RequestedProxyDll $ProxyDll -ManualSkifMode ([bool]$ManualSkif) -LaunchGame ([bool]$Launch)
} catch {
    Write-Host ("ERROR: {0}" -f $_.Exception.Message)
    exit 1
}
