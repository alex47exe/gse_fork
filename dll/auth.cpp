/* Copyright (C) 2019 Mr Goldberg
   This file is part of the Goldberg Emulator

   The Goldberg Emulator is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 3 of the License, or (at your option) any later version.

   The Goldberg Emulator is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Lesser General Public License for more details.

   You should have received a copy of the GNU Lesser General Public
   License along with the Goldberg Emulator; if not, see
   <http://www.gnu.org/licenses/>.  */

#include "dll/auth.h"

// this should be at least as long as SteamGameServer logon time
#define STEAM_TICKET_PROCESS_TIME 0.15

static inline int generate_random_int()
{
    int a;
    randombytes((char *)&a, sizeof(a));
    return a;
}

static uint32 generate_steam_ticket_id() {
    /* not random starts with 2? */
    static uint32 a = 1;
    ++a;
    // this must never return 0, it is reserved for "k_HAuthTicketInvalid" when the auth APIs fail
    if (a == 0) ++a;
    return a;
}

static uint32_t get_ticket_count() {
    static uint32_t a = 0;
    ++a;
    // this must never return 0, on overflow just go back to 1 again
    if (a == 0) a = 1;
    return a;
}


// source: https://github.com/Detanup01/stmsrv/blob/main/Cert/AppTicket.key
// thanks Detanup01 | FAKE APP TICKET KEY
// PSA imports RSA private keys as PKCS#1 DER.
static constexpr char app_ticket_key_der[] =
    "\x30\x82\x02\x5c\x02\x01\x00\x02\x81\x81\x00\xc2\x13\x1c\xe6\x3a\xa5\xfb\x2f\x68\x64\xc8\x96\x59\xa2\x94\xf6\xb5\xf9\xeb\xf8\x06"
    "\xc5\x15\xd0\x85\xb7\xf8\x5f\xf7\xa5\x09\x59\xfa\x8e\x7b\x08\xed\x47\x6d\xea\x52\x87\x66\xb7\xed\xc6\xc6\x51\x27\xa1\x39\x54\x3b"
    "\x95\x11\x0f\x55\x73\xf7\x51\xdc\x85\xe6\xd5\x39\x20\xcc\xad\x25\xe7\xf9\x37\xb7\xae\x33\x9c\xf6\x20\x6f\x48\xb3\x37\x8e\x45\xe3"
    "\xbc\xee\x1d\x80\x9a\xd9\x70\x1a\xa9\xd1\x8f\xba\x9d\xd0\xc7\x95\xc5\x20\x2e\x52\xae\xcf\x0b\xf2\x2b\xd5\x5c\x8e\x83\x9f\x3e\xc0"
    "\x02\xb1\x68\xf2\xf5\xf2\xea\x72\x96\x71\x89\x02\x03\x01\x00\x01\x02\x81\x81\x00\x9c\xa4\x10\x8f\x42\x86\xf5\x56\x2e\x4c\x2a\x1a"
    "\x2f\xfe\xa9\x7c\xf7\x23\xe0\xf1\x2f\x85\xa3\x35\xca\xb7\xd2\x20\xa3\x20\xf1\x8b\x4e\x4f\xf1\xbe\x22\xc5\xa4\x51\x9c\x8a\xec\xbd"
    "\x47\x8d\x48\x43\xf8\x58\x88\x8d\x14\x0a\x1c\xda\xe3\x7d\xd6\x00\x9c\x9c\xf6\xd1\x7a\x26\x93\xa8\x95\xb7\xbb\xa0\x8a\x12\x27\x7b"
    "\x54\x37\xa4\x66\x06\xf1\x36\x3d\x3f\x50\xcf\x74\xde\xf3\x12\x70\x15\x63\x50\x61\xd8\xf0\x25\xa8\x95\xab\x89\xfd\xef\xf2\xfd\x5d"
    "\x50\x61\x3f\x75\x8a\xf6\x53\x73\x34\x26\x1b\xf3\x3b\xb5\x4b\xd4\x1f\xdc\x84\x81\x02\x41\x00\xea\x5b\xd1\xb9\x6b\x31\x8c\x03\xf7"
    "\x0b\xe2\x33\xa0\xd2\x96\xe3\xf4\x67\xf1\x8c\x96\x5e\x4f\xb3\x36\xac\x1a\x08\x69\x15\x8f\x0b\x74\x4e\x9d\xdc\x9b\xf8\x13\x5a\x86"
    "\x52\xa4\xea\xd6\xef\xaa\x29\x65\xbe\xf3\x10\x42\x24\x85\x1b\x0f\xcf\x6e\x60\xb0\xb4\xb2\xf7\x02\x41\x00\xd3\xfe\xfd\x5b\x4a\xbd"
    "\x77\x76\x02\x5d\x01\x96\x93\x78\x50\xbd\x1f\x07\x11\xbc\x4b\x99\x16\x91\x17\x68\x14\xe0\xc3\x9a\xe4\x2d\x09\xab\x0b\x26\xc7\x37"
    "\x4a\xe2\x62\xa8\x24\x2a\x55\x02\x2b\xb5\x82\x61\x68\x9c\xb8\xe7\xda\x19\xbc\x8b\xeb\xca\x6f\xb8\x5f\x7f\x02\x40\x12\x23\x29\x08"
    "\x00\x93\xc5\x12\x49\x7c\x51\xf5\x4c\xec\xff\x60\x84\xf9\xc6\x67\xea\xfb\x41\x8f\xcd\x1b\x64\xa8\x61\xf9\x99\x28\x79\xc7\xdb\xcf"
    "\xc7\x02\x5b\xfd\x15\x88\x2f\xdb\x3c\xe7\x2f\x74\x24\xbb\xb2\x73\xff\xaa\x73\xe2\xb4\x46\x89\x74\x52\x38\xa9\xe1\x02\x40\x18\xb5"
    "\xd5\x24\x49\xfe\xf1\xa8\xc0\xb7\xc4\x92\x9f\x97\xdb\x99\x5f\xbf\x7c\x32\xbd\x81\x17\x9f\x4b\xe2\x26\xe4\xd8\x07\xfa\xe6\xc1\x04"
    "\xbd\xe5\x04\x3d\x8e\xad\xfa\x9f\xec\xaf\x3e\x7f\x65\x46\xdf\xee\xa8\xb9\xf3\xd7\x9a\x95\x7b\x63\xb7\xd5\x3d\xd6\x78\xd3\x02\x40"
    "\x2c\x3b\xa3\x25\x78\x22\x5e\x20\x81\x4a\x1b\x75\x61\x27\x18\x8d\xf9\x89\x87\x6f\xf1\x65\x68\x7c\xff\x0f\xaf\xb3\x96\x53\xb6\xb9"
    "\xd6\xd8\x54\x2f\x7e\xf5\x43\x1b\xd7\x35\x86\xb0\xa1\x86\x9b\xe6\x03\x44\x31\x76\x05\x81\xcd\x2b\x00\x9e\x8f\xee\xb5\xcb\x81\xf7";

static std::vector<uint8_t> sign_auth_data(const std::vector<uint8_t> &data, size_t effective_data_len)
{
    std::vector<uint8_t> signature{};

    if (effective_data_len > data.size()) {
        PRINT_DEBUG("effective app ticket data length exceeds the data buffer");
        return signature;
    }

    psa_status_t status = psa_crypto_init();
    if (status != PSA_SUCCESS) {
        PRINT_DEBUG("PSA crypto initialization failed: %d", static_cast<int>(status));
        return signature;
    }

    constexpr size_t SHA1_DIGEST_LENGTH = 20;
    uint8_t hash[SHA1_DIGEST_LENGTH]{};
    size_t hash_length = 0;
    status = psa_hash_compute(PSA_ALG_SHA_1, data.data(), effective_data_len,
                              hash, sizeof(hash), &hash_length);
    if (status != PSA_SUCCESS || hash_length != sizeof(hash)) {
        PRINT_DEBUG("SHA-1 hashing failed: status=%d length=%zu",
                    static_cast<int>(status), hash_length);
        return signature;
    }

    constexpr psa_algorithm_t signing_algorithm =
        PSA_ALG_RSA_PKCS1V15_SIGN(PSA_ALG_SHA_1);
    psa_key_attributes_t key_attributes = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&key_attributes, PSA_KEY_TYPE_RSA_KEY_PAIR);
    psa_set_key_usage_flags(&key_attributes, PSA_KEY_USAGE_SIGN_HASH);
    psa_set_key_algorithm(&key_attributes, signing_algorithm);

    psa_key_id_t key_id = PSA_KEY_ID_NULL;
    status = psa_import_key(&key_attributes,
                            reinterpret_cast<const uint8_t *>(app_ticket_key_der),
                            sizeof(app_ticket_key_der) - 1, &key_id);
    psa_reset_key_attributes(&key_attributes);
    if (status != PSA_SUCCESS) {
        PRINT_DEBUG("RSA private key import failed: %d", static_cast<int>(status));
        return signature;
    }

    psa_key_attributes_t imported_key_attributes = PSA_KEY_ATTRIBUTES_INIT;
    status = psa_get_key_attributes(key_id, &imported_key_attributes);
    if (status != PSA_SUCCESS) {
        PRINT_DEBUG("RSA private key attribute query failed: %d", static_cast<int>(status));
        psa_reset_key_attributes(&imported_key_attributes);
        const psa_status_t destroy_status = psa_destroy_key(key_id);
        if (destroy_status != PSA_SUCCESS) {
            PRINT_DEBUG("RSA private key cleanup failed: %d", static_cast<int>(destroy_status));
        }
        return signature;
    }

    signature.resize(PSA_SIGN_OUTPUT_SIZE(
        psa_get_key_type(&imported_key_attributes),
        psa_get_key_bits(&imported_key_attributes),
        signing_algorithm));
    psa_reset_key_attributes(&imported_key_attributes);

    size_t signature_length = 0;
    status = psa_sign_hash(key_id, signing_algorithm, hash, hash_length,
                           signature.data(), signature.size(), &signature_length);
    const psa_status_t destroy_status = psa_destroy_key(key_id);
    if (status != PSA_SUCCESS) {
        signature.clear();
        PRINT_DEBUG("RSA signing failed: %d", static_cast<int>(status));
    } else if (destroy_status != PSA_SUCCESS) {
        signature.clear();
        PRINT_DEBUG("RSA private key cleanup failed: %d", static_cast<int>(destroy_status));
    } else {
        signature.resize(signature_length);
    }

#ifndef EMU_RELEASE_BUILD
    auto str = common_helpers::uint8_vector_to_hex_string(signature);
    PRINT_DEBUG("final signature [%zu bytes]:\n  %s", signature.size(), str.c_str());
#endif

    return signature;
}




std::vector<uint8_t> DLC::Serialize() const
{
    PRINT_DEBUG("AppId = %u, Licenses count = %zu", AppId, Licenses.size());

    // we need this variable because we depend on the sizeof, must be 2 bytes
    const uint16_t dlcs_licenses_count = (uint16_t)Licenses.size();
    const size_t dlcs_licenses_total_size =
        Licenses.size() * sizeof(Licenses[0]); // count * element size

    const size_t total_size =
        sizeof(AppId) +
        sizeof(dlcs_licenses_count) +
        dlcs_licenses_total_size;

    std::vector<uint8_t> buffer{};
    buffer.resize(total_size);
    
    uint8_t* pBuffer = &buffer[0];

#define SER_VAR(v) \
*reinterpret_cast<std::remove_const<decltype(v)>::type *>(pBuffer) = v; \
pBuffer += sizeof(v)

    SER_VAR(AppId);
    SER_VAR(dlcs_licenses_count);
    for(uint32_t dlc_license : Licenses) {
        SER_VAR(dlc_license);
    }

#undef SER_VAR

    PRINT_DEBUG("final size = %zu", buffer.size());
    return buffer;
}

std::vector<uint8_t> AppTicketGC::Serialize() const
{
    const uint64_t steam_id = id.ConvertToUint64();

    // must be 24
    constexpr size_t total_size = 
        sizeof(STEAM_APPTICKET_GCLen) +
        sizeof(GCToken) +
        sizeof(steam_id) +
        sizeof(ticketGenDate);

    // check the size at compile time, we must ensure the correct size
#ifndef EMU_RELEASE_BUILD
        static_assert(
            total_size == 24, 
            "AUTH::AppTicketGC::SER calculated size of serialized data != 24 bytes, your compiler has some incorrect sizes"
        );
#endif

    PRINT_DEBUG(
        "\n"
        "  GCToken: " "%" PRIu64 "\n"
        "  user steam_id: " "%" PRIu64 "\n"
        "  ticketGenDate: %u\n"
        "  SER size = %zu",

        GCToken,
        steam_id,
        ticketGenDate,
        total_size
    );
    
    std::vector<uint8_t> buffer{};
    buffer.resize(total_size);
    
    uint8_t* pBuffer = &buffer[0];

#define SER_VAR(v) \
*reinterpret_cast<std::remove_const<decltype(v)>::type *>(pBuffer) = v; \
pBuffer += sizeof(v)

    SER_VAR(STEAM_APPTICKET_GCLen);
    SER_VAR(GCToken);
    SER_VAR(steam_id);
    SER_VAR(ticketGenDate);

#undef SER_VAR

#ifndef EMU_RELEASE_BUILD
    // we nedd a live object until the printf does its job, hence this special handling
    auto str = common_helpers::uint8_vector_to_hex_string(buffer);
    PRINT_DEBUG("final data [%zu bytes]:\n  %s", buffer.size(), str.c_str());
#endif

    return buffer;
}

std::vector<uint8_t> AppTicketSession::Serialize() const
{
    // must be 28
    constexpr size_t total_size =
        sizeof(STEAM_APPTICKET_SESSIONLEN) +
        sizeof(one) +
        sizeof(two) +
        sizeof(ExternalIP) +
        sizeof(InternalIP) +
        sizeof(TimeSinceStartup) +
        sizeof(TicketGeneratedCount);

    // check the size at compile time, we must ensure the correct size
#ifndef EMU_RELEASE_BUILD
    static_assert(
        total_size == 28,
        "AUTH::AppTicketSession::SER calculated size of serialized data != 28 bytes, your compiler has some incorrect sizes"
        );
#endif

    PRINT_DEBUG(
        "\n"
        "  ExternalIP: 0x%08X, InternalIP: 0x%08X\n"
        "  TimeSinceStartup: %u, TicketGeneratedCount: %u\n"
        "  SER size = %zu",

        ExternalIP, InternalIP,
        TimeSinceStartup, TicketGeneratedCount,
        total_size
    );

    std::vector<uint8_t> buffer{};
    buffer.resize(total_size);

    uint8_t *pBuffer = &buffer[0];

#define SER_VAR(v) \
*reinterpret_cast<std::remove_const<decltype(v)>::type *>(pBuffer) = v; \
pBuffer += sizeof(v)

    SER_VAR(STEAM_APPTICKET_SESSIONLEN);
    SER_VAR(one);
    SER_VAR(two);
    SER_VAR(ExternalIP);
    SER_VAR(InternalIP);
    SER_VAR(TimeSinceStartup);
    SER_VAR(TicketGeneratedCount);

#undef SER_VAR

#ifndef EMU_RELEASE_BUILD
    // we nedd a live object until the printf does its job, hence this special handling
    auto str = common_helpers::uint8_vector_to_hex_string(buffer);
    PRINT_DEBUG("final data [%zu bytes]:\n  %s", buffer.size(), str.c_str());
#endif

    return buffer;
}

std::vector<uint8_t> AppTicket::Serialize() const
{
    const uint64_t steam_id = id.ConvertToUint64();

    PRINT_DEBUG(
        "\n"
        "  Version: %u\n"
        "  user steam_id: " "%" PRIu64 "\n"
        "  AppId: %u\n"
        "  ExternalIP: 0x%08X, InternalIP: 0x%08X\n"
        "  TicketGeneratedDate: %u, TicketGeneratedExpireDate: %u\n"
        "  Licenses count: %zu, DLCs count: %zu",

        Version,
        steam_id,
        AppId,
        ExternalIP, InternalIP,
        TicketGeneratedDate, TicketGeneratedExpireDate,
        Licenses.size(), DLCs.size()
    );

    // we need this variable because we depend on the sizeof, must be 2 bytes
    const uint16_t licenses_count = (uint16_t)Licenses.size();
    const size_t licenses_total_size =
        Licenses.size() * sizeof(Licenses[0]); // total count * element size

    // we need this variable because we depend on the sizeof, must be 2 bytes
    const uint16_t dlcs_count = (uint16_t)DLCs.size();
    size_t dlcs_total_size = 0;
    std::vector<std::vector<uint8_t>> serialized_dlcs{};
    for (const DLC &dlc : DLCs) {
        auto dlc_ser = dlc.Serialize();
        dlcs_total_size += dlc_ser.size();
        serialized_dlcs.push_back(dlc_ser);
    }

    //padding
    constexpr uint16_t padding = (uint16_t)0;

    // must be 42
    constexpr size_t static_fields_size =
        sizeof(Version) +
        sizeof(steam_id) +
        sizeof(AppId) +
        sizeof(ExternalIP) +
        sizeof(InternalIP) +
        sizeof(AlwaysZero) +
        sizeof(TicketGeneratedDate) +
        sizeof(TicketGeneratedExpireDate) +

        sizeof(licenses_count) +
        sizeof(dlcs_count) +

        sizeof(padding);

    // check the size at compile time, we must ensure the correct size
#ifndef EMU_RELEASE_BUILD
        static_assert(
            static_fields_size == 42, 
            "AUTH::AppTicket::SER calculated size of serialized data != 42 bytes, your compiler has some incorrect sizes"
        );
#endif

    const size_t total_size =
        static_fields_size +
        licenses_total_size +
        dlcs_total_size;

    PRINT_DEBUG("final size = %zu", total_size);

    std::vector<uint8_t> buffer{};
    buffer.resize(total_size);
    uint8_t* pBuffer = &buffer[0];

#define SER_VAR(v) \
*reinterpret_cast<std::remove_const<decltype(v)>::type *>(pBuffer) = v; \
pBuffer += sizeof(v)

    SER_VAR(Version);
    SER_VAR(steam_id);
    SER_VAR(AppId);
    SER_VAR(ExternalIP);
    SER_VAR(InternalIP);
    SER_VAR(AlwaysZero);
    SER_VAR(TicketGeneratedDate);
    SER_VAR(TicketGeneratedExpireDate);

#ifndef EMU_RELEASE_BUILD
    {
        // we nedd a live object until the printf does its job, hence this special handling
        auto str = common_helpers::uint8_vector_to_hex_string(buffer);
        PRINT_DEBUG("(before licenses + DLCs):\n  %s", str.c_str());
    }
#endif

    /*
        * layout of licenses:
        * ------------------------
        * 2 bytes: count of licenses
        * ------------------------
        * [
        *   ------------------------
        *   | 4 bytes: license element
        *   ------------------------
        * ]
    */
    SER_VAR(licenses_count);
    for(uint32_t license : Licenses) {
        SER_VAR(license);
    }        

    /*
        * layout of DLCs:
        * ------------------------
        * | 2 bytes: count of DLCs
        * ------------------------
        * [
        *   ------------------------
        *   | 4 bytes: app id
        *   ------------------------
        *   | 2 bytes: DLC licenses count
        *   ------------------------
        *   [
        *     4 bytes: DLC license element
        *   ]
        * ]
        */
    SER_VAR(dlcs_count);
    for (const auto &dlc_ser : serialized_dlcs){
        memcpy(pBuffer, dlc_ser.data(), dlc_ser.size());
        pBuffer += dlc_ser.size();
    }

    //padding
    SER_VAR(padding);

#undef SER_VAR

#ifndef EMU_RELEASE_BUILD
    {
        // we nedd a live object until the printf does its job, hence this special handling
        auto str = common_helpers::uint8_vector_to_hex_string(buffer);
        PRINT_DEBUG("final data [%zu bytes]:\n  %s", buffer.size(), str.c_str());
    }
#endif

    return buffer;
}

std::vector<uint8_t> Auth_Data::Serialize() const
{
    /*
        * layout of Auth_Data with GC:
        * ------------------------
        * X bytes: GC data blob (currently 24 bytes)
        * ------------------------
        * X bytes: session data blob (currently 28 bytes)
        * ------------------------
        * 4 bytes: remaining Auth_Data blob size (4 + Y + Z)
        * ------------------------
        * 4 bytes: size of ticket data layout (not blob!, hence blob + 4)
        * ------------------------
        * Y bytes: ticket data blob
        * ------------------------
        * Z bytes: App Ticket signature
        * ------------------------
        * 
        * total layout length = X + 4 + 4 + Y + Z
        */
    
    /*
        * layout of Auth_Data without GC:
        * ------------------------
        * 4 bytes: size of ticket data layout (not blob!, hence blob + 4)
        * ------------------------
        * Y bytes: ticket data blob
        * ------------------------
        * Z bytes: App Ticket signature
        * ------------------------
        * 
        * total layout length = 4 + Y + Z
        */
    const uint64_t steam_id = id.ConvertToUint64();

    PRINT_DEBUG(
        "\n"
        "  HasGC: %u\n"
        "  user steam_id: " "%" PRIu64 "\n"
        "  number: " "%" PRIu64 ,

        (int)HasGC,
        steam_id,
        number
    );

    /*
        * layout of ticket data:
        * ------------------------
        * 4 bytes: size of ticket data layout (not blob!, hence blob + 4)
        * ------------------------
        * Y bytes: ticket data blob
        * ------------------------
        * 
        * total layout length = 4 + Y
        */
    std::vector<uint8_t> tickedData = Ticket.Serialize();
    // we need this variable because we depend on the sizeof, must be 4 bytes
    const uint32_t ticket_data_layout_length =
        sizeof(uint32_t) + // size of this uint32_t because it is included!
        (uint32_t)tickedData.size();

    size_t total_size_without_siglen = ticket_data_layout_length;

    std::vector<uint8_t> GCData{};
    std::vector<uint8_t> SessionData{};
    size_t gc_data_layout_length = 0;
    if (HasGC) {
        /*
            * layout of GC data:
            * ------------------------
            * X bytes: GC data blob (currently 24 bytes)
            * ------------------------
            * X bytes: session data blob (currently 28 bytes)
            * ------------------------
            * 4 bytes: remaining Auth_Data blob size
            * ------------------------
            * 
            * total layout length = X + 4
            */
        GCData = GC.Serialize();
        gc_data_layout_length += GCData.size();
        if (HasSession) {
            SessionData = Session.Serialize();
            gc_data_layout_length += SessionData.size();
        }
        gc_data_layout_length += sizeof(uint32_t);
        
        total_size_without_siglen += gc_data_layout_length;
    }

    const size_t final_buffer_size = total_size_without_siglen + STEAM_APPTICKET_SIGLEN;
    PRINT_DEBUG("size without sig len = %zu, size with sig len (final size) = %zu",
        total_size_without_siglen,
        final_buffer_size
    );
    
    std::vector<uint8_t> buffer;
    buffer.resize(final_buffer_size);

    uint8_t* pBuffer = &buffer[0];
    
#define SER_VAR(v) \
*reinterpret_cast<std::remove_const<decltype(v)>::type *>(pBuffer) = v; \
pBuffer += sizeof(v)

    // serialize the GC data first
    if (HasGC) {
        memcpy(pBuffer, GCData.data(), GCData.size());
        pBuffer += GCData.size();

        // Handle session data if applicable
        if (HasSession) {
            memcpy(pBuffer, SessionData.data(), SessionData.size());
            pBuffer += SessionData.size();
        }

        // when GC data is written (HasGC),
        // the next 4 bytes after the GCData will be the length of the remaining data in the final buffer
        // i.e. final buffer size - length of GCData layout
        // i.e. ticket data length + STEAM_APPTICKET_SIGLEN
        //
        // notice that we subtract the entire layout length, not just GCData.size(),
        // otherwise these next 4 bytes will include themselves!
        uint32_t remaining_length = (uint32_t)(final_buffer_size - gc_data_layout_length);
        SER_VAR(remaining_length);
    }
    
    // serialize the ticket data
    SER_VAR(ticket_data_layout_length);
    memcpy(pBuffer, tickedData.data(), tickedData.size());
    
#ifndef EMU_RELEASE_BUILD
    {
        // we nedd a live object until the printf does its job, hence this special handling
        auto str = common_helpers::uint8_vector_to_hex_string(buffer);
        PRINT_DEBUG("final data (before signature) [%zu bytes]:\n  %s", buffer.size(), str.c_str());
    }
#endif

    //Todo make a signature
    std::vector<uint8_t> signature = sign_auth_data(tickedData, total_size_without_siglen);
    if (signature.size() == STEAM_APPTICKET_SIGLEN) {
        memcpy(buffer.data() + total_size_without_siglen, signature.data(), signature.size());

#ifndef EMU_RELEASE_BUILD
        {
            // we nedd a live object until the printf does its job, hence this special handling
            auto str = common_helpers::uint8_vector_to_hex_string(buffer);
            PRINT_DEBUG("final data (after signature) [%zu bytes]:\n  %s", buffer.size(), str.c_str());
        }
#endif

    } else {
        PRINT_DEBUG("signature size [%zu] is invalid", signature.size());
    }

#undef SER_VAR

    return buffer;
}



void Auth_Manager::ticket_callback(void *object, Common_Message *msg)
{
    // PRINT_DEBUG_ENTRY();

    Auth_Manager *auth_manager = (Auth_Manager *)object;
    auth_manager->Callback(msg);
}

Auth_Manager::Auth_Manager(class Settings *settings, class Networking *network, class SteamCallBacks *callbacks)
{
    this->network = network;
    this->settings = settings;
    this->callbacks = callbacks;

    this->network->setCallback(CALLBACK_ID_AUTH_TICKET, settings->get_local_steam_id(), &Auth_Manager::ticket_callback, this);
    this->network->setCallback(CALLBACK_ID_USER_STATUS, settings->get_local_steam_id(), &Auth_Manager::ticket_callback, this);
}

Auth_Manager::~Auth_Manager()
{
    this->network->rmCallback(CALLBACK_ID_AUTH_TICKET, settings->get_local_steam_id(), &Auth_Manager::ticket_callback, this);
    this->network->rmCallback(CALLBACK_ID_USER_STATUS, settings->get_local_steam_id(), &Auth_Manager::ticket_callback, this);
}


void Auth_Manager::launch_callback(CSteamID id, EAuthSessionResponse resp, double delay)
{
    ValidateAuthTicketResponse_t data{};
    data.m_SteamID = id;
    data.m_eAuthSessionResponse = resp;
    data.m_OwnerSteamID = id;
    callbacks->addCBResult(data.k_iCallback, &data, sizeof(data), delay);
}

void Auth_Manager::launch_callback_gs_steam2(CSteamID steam_id, uint32_t user_id, bool approved)
{
    if (approved) {
        // Fire Steam2 callback.
        GSClientSteam2Accept_t data2{};
        data2.m_UserID = user_id;
        data2.m_SteamID = steam_id.ConvertToUint64();
        callbacks->addCBResult(data2.k_iCallback, &data2, sizeof(data2), STEAM_TICKET_PROCESS_TIME);

        // Fire Steam3 callback.
        GSClientApprove_t data3{};
        data3.m_SteamID = data3.m_OwnerSteamID = steam_id;
        callbacks->addCBResult(data3.k_iCallback, &data3, sizeof(data3), STEAM_TICKET_PROCESS_TIME * 2.0);
    } else {
        // Fire Steam2 callback. Only one of these is actually needed to kick the client.
        GSClientSteam2Deny_t data2{};
        data2.m_UserID = user_id;
        data2.m_eSteamError = k_EDenyNotLoggedOn; //TODO: other reasons?
        callbacks->addCBResult(data2.k_iCallback, &data2, sizeof(data2), STEAM_TICKET_PROCESS_TIME);

        /*
        GSClientDeny_t data3{};
        data3.m_SteamID = steam_id;
        data3.m_eDenyReason = k_EDenyNotLoggedOn;
        callbacks->addCBResult(data3.k_iCallback, &data3, sizeof(data3), STEAM_TICKET_PROCESS_TIME * 2.0);
        */
    }
}

void Auth_Manager::launch_callback_gs(CSteamID id, bool approved)
{
    if (approved) {
        GSClientApprove_t data{};
        data.m_SteamID = data.m_OwnerSteamID = id;
        callbacks->addCBResult(data.k_iCallback, &data, sizeof(data), STEAM_TICKET_PROCESS_TIME);
    } else {
        GSClientDeny_t data{};
        data.m_SteamID = id;
        data.m_eDenyReason = k_EDenyNotLoggedOn; //TODO: other reasons?
        callbacks->addCBResult(data.k_iCallback, &data, sizeof(data), STEAM_TICKET_PROCESS_TIME);
    }
}

Auth_Data Auth_Manager::getTicketData( void *pTicket, int cbMaxTicket, uint32 *pcbTicket, bool add_session_header )
{

#define IP4_AS_DWORD_LITTLE_ENDIAN(a,b,c,d) (((uint32_t)d)<<24 | ((uint32_t)c)<<16 | ((uint32_t)b)<<8 | (uint32_t)a)

    Auth_Data ticket_data{};
    CSteamID steam_id = settings->get_local_steam_id();
    if (settings->enable_new_app_ticket)
    {
        ticket_data.id = steam_id;
        ticket_data.number = generate_steam_ticket_id();
        ticket_data.Ticket.Version = 4;
        ticket_data.Ticket.id = steam_id;
        ticket_data.Ticket.AppId = settings->get_local_game_id().AppID();
        ticket_data.Ticket.ExternalIP = IP4_AS_DWORD_LITTLE_ENDIAN(127, 0, 0, 1); //TODO
        ticket_data.Ticket.InternalIP = IP4_AS_DWORD_LITTLE_ENDIAN(127, 0, 0, 1);
        ticket_data.Ticket.AlwaysZero = 0;
        const auto curTime = std::chrono::system_clock::now();
        const auto GenDate = std::chrono::duration_cast<std::chrono::seconds>(curTime.time_since_epoch());
        ticket_data.Ticket.TicketGeneratedDate = (uint32_t)GenDate.count();
        uint32_t expTime = (uint32_t)(GenDate + std::chrono::hours(24)).count();
        ticket_data.Ticket.TicketGeneratedExpireDate = expTime;
        ticket_data.Ticket.Licenses.resize(0);
        ticket_data.Ticket.Licenses.push_back(0); //TODO
        unsigned int dlcCount = settings->DLCCount();
        ticket_data.Ticket.DLCs.resize(0);  //currently set to 0
        for (unsigned i = 0; i < dlcCount; ++i)
        {
            DLC dlc;
            AppId_t appid;
            bool available;
            std::string name;
            if (!settings->getDLC(i, appid, available, name)) break;
            dlc.AppId = (uint32_t)appid;
            dlc.Licenses.resize(0); //TODO
            ticket_data.Ticket.DLCs.push_back(dlc);
        }
        ticket_data.HasGC = false;
        if (settings->use_gc_token)
        {
            ticket_data.HasGC = true;
            ticket_data.HasSession = add_session_header;
            ticket_data.GC.GCToken = ((uint64_t)ticket_data.number << 32) | (uint64_t)generate_random_int();
            ticket_data.GC.id = steam_id;
            ticket_data.GC.ticketGenDate = (uint32_t)GenDate.count();
            ticket_data.Session.ExternalIP = IP4_AS_DWORD_LITTLE_ENDIAN(127, 0, 0, 1);
            ticket_data.Session.InternalIP = IP4_AS_DWORD_LITTLE_ENDIAN(127, 0, 0, 1);
            ticket_data.Session.TimeSinceStartup = (uint32_t)std::chrono::duration_cast<std::chrono::seconds>(curTime - startup_time).count();
            ticket_data.Session.TicketGeneratedCount = get_ticket_count();
        }
        std::vector<uint8_t> ser = ticket_data.Serialize();
        uint32_t ser_size = static_cast<uint32_t>(ser.size());
        if (static_cast<uint32_t>(cbMaxTicket) >= ser_size) {
            memcpy(pTicket, ser.data(), ser_size);
            *pcbTicket = ser_size;
        } else {
            *pcbTicket = 0;
        }
    }
    else
    {
        ticket_data.id = steam_id;
        ticket_data.number = generate_steam_ticket_id();

        memset(pTicket, 0, cbMaxTicket);

        uint32_t gc_len = STEAM_APPTICKET_GCLen;
        uint64_t token = ((uint64_t)ticket_data.number << 32) | (uint64_t)generate_random_int();
        uint64_t steam_id_buff = steam_id.ConvertToUint64();
        uint32_t ticket_gen_date = (uint32_t)std::chrono::system_clock::now().time_since_epoch().count();

        uint8_t *pBuffer = (uint8_t *)pTicket;

#define SER_VAR(v) \
*reinterpret_cast<std::remove_const<decltype(v)>::type *>(pBuffer) = v; \
pBuffer += sizeof(v)

        SER_VAR(gc_len);
        SER_VAR(token);
        SER_VAR(steam_id_buff);
        SER_VAR(ticket_gen_date);

#undef SER_VAR

        *pcbTicket = STEAM_TICKET_MIN_SIZE;
    }

#undef IP4_AS_DWORD_LITTLE_ENDIAN

    return ticket_data;
}

HAuthTicket Auth_Manager::getTicket( void *pTicket, int cbMaxTicket, uint32 *pcbTicket )
{
    if (settings->enable_new_app_ticket)
    {
        if (cbMaxTicket < STEAM_TICKET_MIN_SIZE_NEW) return k_HAuthTicketInvalid;
    }
    else
    {
        if (cbMaxTicket < STEAM_TICKET_MIN_SIZE) return k_HAuthTicketInvalid;
        if (cbMaxTicket > STEAM_AUTH_TICKET_SIZE) cbMaxTicket = STEAM_AUTH_TICKET_SIZE;
    }
    
    Auth_Data ticket_data = getTicketData(pTicket, cbMaxTicket, pcbTicket, true);

    if (*pcbTicket == 0) {
        return k_HAuthTicketInvalid;
    }

    GetAuthSessionTicketResponse_t data{};
    data.m_hAuthTicket = (HAuthTicket)ticket_data.number;
    data.m_eResult = EResult::k_EResultOK;
    
    callbacks->addCBResult(data.k_iCallback, &data, sizeof(data), STEAM_TICKET_PROCESS_TIME);
    outbound.push_back(ticket_data);

    return data.m_hAuthTicket;
}

HAuthTicket Auth_Manager::getWebApiTicket( const char* pchIdentity )
{
    // https://docs.unity.com/ugs/en-us/manual/authentication/manual/platform-signin-steam
    GetTicketForWebApiResponse_t data{};

    uint32 cbTicket = 0;
    Auth_Data ticket_data = getTicketData(data.m_rgubTicket, sizeof(data.m_rgubTicket), &cbTicket, true);

    if (cbTicket > sizeof(data.m_rgubTicket))
        return k_HAuthTicketInvalid;

    data.m_cubTicket = (int)cbTicket;
    data.m_hAuthTicket = (HAuthTicket)ticket_data.number;
    data.m_eResult = EResult::k_EResultOK;
    callbacks->addCBResult(data.k_iCallback, &data, sizeof(data), STEAM_TICKET_PROCESS_TIME);
    outbound.push_back(ticket_data);

    return data.m_hAuthTicket;
}

CSteamID Auth_Manager::fakeUser()
{
    Auth_Data data = {};
    data.id = generate_steam_id_anonserver(); // not k_EAccountTypeAnonUser
    inbound.push_back(data);
    return data.id;
}

void Auth_Manager::cancelTicket(uint32 number)
{
    auto ticket = std::find_if(outbound.begin(), outbound.end(), [&number](Auth_Data const& item) { return item.number == number; });
    if (outbound.end() == ticket)
        return;

    Auth_Ticket *auth_ticket = new Auth_Ticket();
    auth_ticket->set_number(number);
    auth_ticket->set_type(Auth_Ticket::CANCEL);
    Common_Message msg;
    msg.set_source_id(settings->get_local_steam_id().ConvertToUint64());
    msg.set_allocated_auth_ticket(auth_ticket);
    network->sendToAll(&msg, true);

    outbound.erase(ticket);
}

bool Auth_Manager::SendSteam2UserConnect( uint32 unUserID, const void *pvRawKey, uint32 unKeyLen, uint32 unIPPublic, uint16 usPort, const void *pvCookie, uint32 cubCookie, CSteamID *pSteamIDUser )
{
    // pvRawKey is Steam2 auth ticket, it comes from Steam.dll.
    // pvCookie is Steam3 auth ticket, it comes from us.
    // Steam3 ticket is technically optional but it should always be there if the client is using Goldberg
    // so there's no real need to check Steam2 ticket.

    // HACK: Generate Steam ID from IP address for unknown clients.
    CSteamID fallbackID(unIPPublic, k_EUniversePublic, k_EAccountTypeIndividual);
    Auth_Data data = validateTicket(pvCookie, cubCookie, fallbackID, pSteamIDUser);
    if (!data.id.IsValid())
        return false;

    for (auto & t : inbound) {
        if (t.id == data.id) {
            //Should this return false?
            launch_callback_gs_steam2(data.id, unUserID, true);
            return true;
        }
    }

    inbound.push_back(data);
    launch_callback_gs_steam2(data.id, unUserID, true);
    return true;
}

bool Auth_Manager::SendUserConnectAndAuthenticate( uint32 unIPClient, const void *pvAuthBlob, uint32 cubAuthBlobSize, CSteamID *pSteamIDUser )
{
    // HACK: Generate Steam ID from IP address for unknown clients.
    CSteamID fallbackID(unIPClient, k_EUniversePublic, k_EAccountTypeIndividual);
    Auth_Data data = validateTicket(pvAuthBlob, cubAuthBlobSize, fallbackID, pSteamIDUser);
    if (!data.id.IsValid())
        return false;

    for (auto & t : inbound) {
        if (t.id == data.id) {
            //Should this return false?
            launch_callback_gs(data.id, true);
            return true;
        }
    }

    inbound.push_back(data);
    launch_callback_gs(data.id, true);
    return true;
}

Auth_Data Auth_Manager::validateTicket(const void *pAuthTicket, uint32 cbAuthTicket, CSteamID fallbackID, CSteamID *pSteamIDUser)
{
    if (cbAuthTicket < STEAM_TICKET_MIN_SIZE)
        return {};

    Auth_Data data;
    if (*(uint32 *)pAuthTicket == 0x554d4548) { // "HEMU"
        // This is a SmartSteamEmu ticket.
        // 0x00: header magic
        // 0x04: ticket version
        // 0x08: external IP
        // 0x0c: zero
        // 0x10: Steam ID
        // rest is unknown
        PRINT_DEBUG("SmartSteamEmu ticket detected");
        uint32 version;
        memcpy(&version, (char *)pAuthTicket + 0x04, sizeof(version));
        if (version != 315)
            return {};

        uint64 id;
        memcpy(&id, (char *)pAuthTicket + 0x10, sizeof(id));
        data.id = CSteamID(id);
        data.number = 0;
    } else if (*(uint32 *)((char *)pAuthTicket + 0x08) == 0x726576) {
        // This is a RevEmu ticket.
        PRINT_DEBUG("RevEmu ticket detected");
        uint32 version;
        memcpy(&version, (char *)pAuthTicket + 0x00, sizeof(version));
        if (version < 83 || cbAuthTicket < 0xa8)
            return {};

        uint64 id;
        memcpy(&id, (char *)pAuthTicket + 0x10, sizeof(id));
        data.id = CSteamID(id);
        data.number = 0;
    } else if (*(uint32 *)pAuthTicket == STEAM_APPTICKET_GCLen) {
        // Assume this is a standard Steam ticket. Used by us and real Steam.
        // TODO: More robust checks.
        PRINT_DEBUG("standard ticket detected");
        uint32 number;
        memcpy(&number, ((char *)pAuthTicket) + 0x08, sizeof(number));
        uint64 id;
        memcpy(&id, (char *)pAuthTicket + 0x0c, sizeof(id));
        data.id = CSteamID(id);
        data.number = number;
    } else if (settings->block_unknown_clients) {
        PRINT_DEBUG("unrecognized ticket format, rejecting");
        return {};
    } else if (fallbackID.IsValid()) {
        PRINT_DEBUG("unrecognized ticket format");
        data.id = fallbackID;
        data.number = 0;
    } else {
        PRINT_DEBUG("unrecognized ticket format and no fallback steam id is provided, rejecting");
        return {};
    }

    data.created = std::chrono::high_resolution_clock::now();
    if (pSteamIDUser) *pSteamIDUser = data.id;
    return data;
}

EBeginAuthSessionResult Auth_Manager::beginAuth(const void *pAuthTicket, int cbAuthTicket, CSteamID steamID)
{
    Auth_Data data = validateTicket(pAuthTicket, cbAuthTicket, steamID, nullptr);
    if (!data.id.IsValid() || data.id != steamID)
        return k_EBeginAuthSessionResultInvalidTicket;

    for (auto & t : inbound) {
        if (t.id == data.id && !check_timedout(t.created, STEAM_TICKET_PROCESS_TIME)) {
            return k_EBeginAuthSessionResultDuplicateRequest;
        }
    }

    inbound.push_back(data);
    launch_callback(steamID, k_EAuthSessionResponseOK, STEAM_TICKET_PROCESS_TIME);
    return k_EBeginAuthSessionResultOK;
}

uint32 Auth_Manager::countInboundAuth()
{
    return static_cast<uint32>(inbound.size());
}

bool Auth_Manager::endAuth(CSteamID id)
{
    bool erased = false;
    auto t = std::begin(inbound);
    while (t != std::end(inbound)) {
        if (t->id == id) {
            erased = true;
            t = inbound.erase(t);
        } else {
            ++t;
        }
    }

    return erased;
}



void Auth_Manager::Callback(Common_Message *msg)
{
    if (msg->has_low_level()) {
        if (msg->low_level().type() == Low_Level::CONNECT) {
            
        }

        if (msg->low_level().type() == Low_Level::DISCONNECT) {
            PRINT_DEBUG("TICKET DISCONNECT");
            auto t = std::begin(inbound);
            while (t != std::end(inbound)) {
                if (t->id.ConvertToUint64() == msg->source_id()) {
                    launch_callback(t->id, k_EAuthSessionResponseUserNotConnectedToSteam);
                    t = inbound.erase(t);
                } else {
                    ++t;
                }
            }
        }
    }

    if (msg->has_auth_ticket()) {
        if (msg->auth_ticket().type() == Auth_Ticket::CANCEL) {
            PRINT_DEBUG("TICKET CANCEL " "%" PRIu64, msg->source_id());
            uint32 number = msg->auth_ticket().number();
            auto t = std::begin(inbound);
            while (t != std::end(inbound)) {
                if (t->id.ConvertToUint64() == msg->source_id() && t->number == number) {
                    PRINT_DEBUG("TICKET CANCELED");
                    launch_callback(t->id, k_EAuthSessionResponseAuthTicketCanceled);
                    t = inbound.erase(t);
                } else {
                    ++t;
                }
            }
        }
    }
}
