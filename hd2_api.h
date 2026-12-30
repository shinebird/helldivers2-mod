#pragma once
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
 
namespace hd2api {
 
constexpr uint64_t MURMUR_M  = 0xC6A4A7935BD1E995ULL;
constexpr uint64_t EPOCH_1601_TO_1970 = 0x019DB1DED53E8000ULL;
constexpr uint32_t ACTIVITY_ID = 2140130854u;
 
namespace vtoff {
    constexpr size_t SIGN_SVC   = 0x10;
    constexpr size_t FINAL_SVC  = 0x128;
    constexpr size_t UPDATE_SVC = 0x138;

    constexpr size_t GET_DIGEST      = 0x38;
    constexpr size_t CREATE_CTX      = 0x5D8;
    constexpr size_t GET_KEY_ID      = 0x600;

    constexpr size_t SHA256_FINAL    = 0xA0;

    constexpr size_t SHA256_UPDATE   = 0x40;
    constexpr size_t GET_KEY_NAME    = 0x70;
}
 
struct HdSession {
    uint64_t crypto_ctx;
    uint64_t signing_ctx;
    const char* key_id;
    uint64_t key_name_hash;
    uint64_t ct;
    uint64_t _pad28;
    uint64_t xor_key;
    char key_name_buf[16];
    uint64_t key_name_size;
    uint64_t key_name_cap;
};
static_assert(sizeof(HdSession) == 0x58, "HdSession size mismatch");
 
class GameCrypto {
public:
    using FnCreateCtx    = void*       (__fastcall*)(void* session);
    using FnSha256Update = void        (__fastcall*)(void* ctx, const void* data, uint64_t len);
    using FnSha256Final  = void        (__fastcall*)(void* ctx, uint64_t mode);
    using FnGetDigest    = void        (__fastcall*)(void* ctx, void* out32);
    using FnGetKeyId     = const char* (__fastcall*)(int slot);
    using FnGetKeyName   = const char* (__fastcall*)();

private:
    uintptr_t crypto_ctx_ = 0;

    FnCreateCtx    fn_create_ctx_    = nullptr;
    FnSha256Update fn_sha256_update_ = nullptr;
    FnSha256Final  fn_sha256_final_  = nullptr;
    FnGetDigest    fn_get_digest_    = nullptr;
    FnGetKeyId     fn_get_key_id_    = nullptr;
    FnGetKeyName   fn_get_key_name_  = nullptr;

    static uintptr_t read_ptr(uintptr_t addr)
    {
        return *reinterpret_cast<uintptr_t*>(addr);
    }

    static bool valid(uintptr_t p)
    {
        return p > 0x10000 && p < 0x00007FFFFFFFFFFFULL;
    }

    // ---- SEH 包装 (独立 static 函数, 无对象展开, 不会触发 C2712) ----
    // 这些 wrapper 在游戏更新导致虚表偏移错位时返回失败而非带飞进程.
    static void* seh_call_create(FnCreateCtx fn, void* session)
    {
        if (!fn) return nullptr;
        __try { return fn(session); }
        __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
    }
    static bool seh_call_update(FnSha256Update fn, void* ctx, const void* data, uint64_t len)
    {
        if (!fn || !ctx) return false;
        __try { fn(ctx, data, len); return true; }
        __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    }
    static bool seh_call_final(FnSha256Final fn, void* ctx, uint64_t mode)
    {
        if (!fn || !ctx) return false;
        __try { fn(ctx, mode); return true; }
        __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    }
    static bool seh_call_digest(FnGetDigest fn, void* ctx, void* out32)
    {
        if (!fn || !ctx) return false;
        __try { fn(ctx, out32); return true; }
        __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
    }
    static const char* seh_call_get_key_id(FnGetKeyId fn, int slot)
    {
        if (!fn) return nullptr;
        __try { return fn(slot); }
        __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
    }
    static const char* seh_call_get_key_name(FnGetKeyName fn)
    {
        if (!fn) return nullptr;
        __try { return fn(); }
        __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
    }

public:
    bool init(uintptr_t crypto_ctx)
    {
        crypto_ctx_ = crypto_ctx;
        if (!valid(crypto_ctx))
            return false;

        uintptr_t svc_sign  = read_ptr(crypto_ctx + vtoff::SIGN_SVC);
        uintptr_t svc_final = read_ptr(crypto_ctx + vtoff::FINAL_SVC);
        uintptr_t svc_upd   = read_ptr(crypto_ctx + vtoff::UPDATE_SVC);

        if (!valid(svc_sign))
            return false;

        fn_create_ctx_    = reinterpret_cast<FnCreateCtx>   (read_ptr(svc_sign  + vtoff::CREATE_CTX));
        fn_get_digest_    = reinterpret_cast<FnGetDigest>   (read_ptr(svc_sign  + vtoff::GET_DIGEST));
        fn_get_key_id_    = reinterpret_cast<FnGetKeyId>    (read_ptr(svc_sign  + vtoff::GET_KEY_ID));
        fn_sha256_final_  = svc_final ? reinterpret_cast<FnSha256Final> (read_ptr(svc_final + vtoff::SHA256_FINAL))  : nullptr;
        fn_sha256_update_ = svc_upd   ? reinterpret_cast<FnSha256Update>(read_ptr(svc_upd   + vtoff::SHA256_UPDATE)) : nullptr;
        fn_get_key_name_  = svc_upd   ? reinterpret_cast<FnGetKeyName>  (read_ptr(svc_upd   + vtoff::GET_KEY_NAME))  : nullptr;

        return fn_create_ctx_ && fn_sha256_update_ && fn_sha256_final_ &&
               fn_get_digest_ && fn_get_key_id_    && fn_get_key_name_;
    }

    uintptr_t ctx() const { return crypto_ctx_; }

    void* create_signing_ctx()
    {
        if (!fn_create_ctx_) return nullptr;
        uintptr_t svc_sign = read_ptr(crypto_ctx_ + vtoff::SIGN_SVC);
        if (!valid(svc_sign)) return nullptr;
        return seh_call_create(fn_create_ctx_, reinterpret_cast<void*>(svc_sign));
    }

    bool sha256_update(void* ctx, const void* data, size_t len)
    {
        return seh_call_update(fn_sha256_update_, ctx, data, static_cast<uint64_t>(len));
    }

    bool sha256_final(void* ctx)
    {
        return seh_call_final(fn_sha256_final_, ctx, 7);
    }

    bool get_signature(void* ctx, uint8_t out[32])
    {
        if (!fn_get_digest_ || !ctx) return false;
        std::memset(out, 0, 32);
        if (!seh_call_digest(fn_get_digest_, ctx, out)) return false;
        return *reinterpret_cast<uint32_t*>(out) != 0;
    }

    std::string get_key_id()
    {
        const char* p = seh_call_get_key_id(fn_get_key_id_, 7);
        return p ? std::string(p) : std::string();
    }
 
    std::string get_key_name()
    {
        const char* p = seh_call_get_key_name(fn_get_key_name_);
        return p ? std::string(p) : std::string();
    }
};
 
inline uint64_t read_u64_le(const uint8_t* p)
{
    uint64_t v = 0;
    std::memcpy(&v, p, 8);
    return v;
}
 
inline uint64_t murmur64a_body(const void* key, size_t len, uint64_t h)
{
    const auto* data = static_cast<const uint8_t*>(key);
    const size_t nblocks = len / 8;
 
    for (size_t i = 0; i < nblocks; ++i) {
        uint64_t k = read_u64_le(data + i * 8);
        k *= MURMUR_M;
        k ^= k >> 47;
        k *= MURMUR_M;
        h ^= k;
        h *= MURMUR_M;
    }
 
    const uint8_t* tail = data + nblocks * 8;
    switch (len & 7) {
    case 7: h ^= uint64_t(tail[6]) << 48; [[fallthrough]];
    case 6: h ^= uint64_t(tail[5]) << 40; [[fallthrough]];
    case 5: h ^= uint64_t(tail[4]) << 32; [[fallthrough]];
    case 4: h ^= uint64_t(tail[3]) << 24; [[fallthrough]];
    case 3: h ^= uint64_t(tail[2]) << 16; [[fallthrough]];
    case 2: h ^= uint64_t(tail[1]) << 8;  [[fallthrough]];
    case 1: h ^= uint64_t(tail[0]);
            h *= MURMUR_M;
    default: break;
    }
    return h;
}
 
inline uint64_t murmur64a_finalize(uint64_t h)
{
    h ^= h >> 47;
    h *= MURMUR_M;
    return h;
}
 
inline uint32_t compute_object_id(const std::string& uuid_str)
{
    uint64_t h = murmur64a_body(uuid_str.data(), uuid_str.size(), 0);
    h = murmur64a_finalize(h);
    return static_cast<uint32_t>(h >> 32);
}
 
inline uint64_t compute_key_name_hash(const std::string& key_name)
{
    uint64_t h_init = key_name.size() * MURMUR_M;
    uint64_t h = murmur64a_body(key_name.data(), key_name.size(), h_init);
    return murmur64a_finalize(h);
}
 
inline uint64_t filetime_to_unix_us()
{
    FILETIME ft{};
    GetSystemTimeAsFileTime(&ft);
    uint64_t t = (uint64_t(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    if (t < EPOCH_1601_TO_1970)
        return 0;
    return (t - EPOCH_1601_TO_1970) / 10;
}
 
inline uint64_t compute_xor_key(uint64_t ct, uint64_t key_name_hash)
{
    uint64_t h = murmur64a_finalize(key_name_hash);
    h = murmur64a_finalize(h);
    uint64_t time_bucket = (ct / 1000000ULL) / 30ULL;
    return MURMUR_M * (time_bucket ^ h);
}
 
inline void xor_encrypt_inplace(uint8_t* data, size_t len, uint64_t xor_key)
{
    uint8_t kb[8];
    std::memcpy(kb, &xor_key, 8);
    for (size_t i = 0; i < len; ++i)
        data[i] ^= kb[i & 7];
}
 
inline std::string xor_encrypt_copy(const std::string& body, uint64_t xor_key)
{
    std::string out = body;
    xor_encrypt_inplace(reinterpret_cast<uint8_t*>(&out[0]), out.size(), xor_key);
    return out;
}
 
inline std::string base64_encode(const uint8_t* data, size_t len)
{
    static const char tbl[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve(((len + 2) / 3) * 4);
    for (size_t i = 0; i < len; i += 3) {
        uint32_t n = uint32_t(data[i]) << 16;
        if (i + 1 < len) n |= uint32_t(data[i + 1]) << 8;
        if (i + 2 < len) n |= uint32_t(data[i + 2]);
        out.push_back(tbl[(n >> 18) & 63]);
        out.push_back(tbl[(n >> 12) & 63]);
        out.push_back((i + 1 < len) ? tbl[(n >> 6) & 63] : '=');
        out.push_back((i + 2 < len) ? tbl[n & 63] : '=');
    }
    return out;
}
 
inline std::string generate_uuid()
{
    uint8_t b[16];
    HMODULE advapi = GetModuleHandleA("advapi32.dll");
    using RtlGenRandomFn = BOOLEAN(APIENTRY*)(PVOID, ULONG);
    auto rtl = advapi ? reinterpret_cast<RtlGenRandomFn>(GetProcAddress(advapi, "SystemFunction036")) : nullptr;
    if (rtl)
        rtl(b, sizeof(b));
    else
        for (auto& x : b) x = static_cast<uint8_t>(rand() & 0xFF);
    b[6] = (b[6] & 0x0F) | 0x40;
    b[8] = (b[8] & 0x3F) | 0x80;
 
    char buf[64];
    snprintf(buf, sizeof(buf),
        "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7],
        b[8], b[9], b[10], b[11], b[12], b[13], b[14], b[15]);
    return buf;
}
 
inline std::string bc_json_escape(const std::string& s)
{
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        if (c == '"' || c == '\\') out.push_back('\\');
        out.push_back(c);
    }
    return out;
}
 
inline std::string build_json_body(
    uint32_t activity_id,
    const std::string& gmi_str,
    const std::string& mission_id,
    uint32_t object_id,
    const std::vector<std::string>& participants)
{
    std::string j;
    j.reserve(512);
    j += "{\"activityId32\":";
    j += std::to_string(activity_id);
    j += ",\"gmiStr\":\"";
    j += bc_json_escape(gmi_str);
    j += "\",\"missionId\":\"";
    j += bc_json_escape(mission_id);
    j += "\",\"objectId\":";
    j += std::to_string(object_id);
    j += ",\"participants\":[";
    for (size_t i = 0; i < participants.size(); ++i) {
        if (i) j += ",";
        j += "\"" + bc_json_escape(participants[i]) + "\"";
    }
    j += "]}";
    return j;
}
 
struct SignResult {
    std::string signature_b64;
    uint64_t ct         = 0;
    uint64_t xor_key    = 0;
    bool ok             = false;
};
 
inline SignResult sign_body(
    GameCrypto& crypto,
    void* signing_ctx,
    const std::string& key_id,
    const std::string& key_name,
    const std::string& json_body)
{
    SignResult r;
    if (!signing_ctx || key_id.empty() || key_name.empty() || json_body.empty())
        return r;

    r.ct = filetime_to_unix_us();
    uint64_t knh = compute_key_name_hash(key_name);
    r.xor_key = compute_xor_key(r.ct, knh);

    std::string encrypted = xor_encrypt_copy(json_body, r.xor_key);

    uint8_t xk_bytes[8];
    std::memcpy(xk_bytes, &r.xor_key, 8);

    if (!crypto.sha256_update(signing_ctx, key_id.data(), key_id.size())) return r;
    if (!crypto.sha256_update(signing_ctx, xk_bytes, 8))                  return r;
    if (!crypto.sha256_update(signing_ctx, encrypted.data(), encrypted.size())) return r;
    if (!crypto.sha256_final(signing_ctx)) return r;

    uint8_t digest[32]{};
    r.ok = crypto.get_signature(signing_ctx, digest);
    if (r.ok)
        r.signature_b64 = base64_encode(digest, sizeof(digest));

    return r;
}
 
struct ApiRequest {
    std::string url;
    std::string body;
    std::string host;
    std::string path;
    std::string user_agent;
    std::string authorization;
    std::string key_id;
    std::string x_signature;
    uint64_t ct = 0;
};
 
inline ApiRequest build_mission_activity_request(
    GameCrypto& crypto,
    void* signing_ctx,
    const std::string& gmi_str,
    const std::string& auth_token,
    const std::vector<std::string>& participants)
{
    ApiRequest req;
    req.host = "api.live.prod.thehelldiversgame.com";
    req.path = "/api/Operation/Mission/Activity";
    req.url  = "https://" + req.host + req.path;
 
    std::string key_id   = crypto.get_key_id();
    std::string key_name = crypto.get_key_name();
    req.key_id       = key_id;
    req.user_agent   = key_name;
    req.authorization = auth_token;
 
    std::string mission_id = generate_uuid();
    uint32_t object_id = compute_object_id(mission_id);
 
    req.body = build_json_body(ACTIVITY_ID, gmi_str, mission_id, object_id, participants);
 
    SignResult sig = sign_body(crypto, signing_ctx, key_id, key_name, req.body);
    req.x_signature = sig.signature_b64;
    req.ct          = sig.ct;
 
    return req;
}
 
inline std::string hex_encode(const void* data, size_t len)
{
    static const char kHex[] = "0123456789ABCDEF";
    const auto* p = static_cast<const uint8_t*>(data);
    std::string out(len * 2, '\0');
    for (size_t i = 0; i < len; ++i) {
        out[i * 2 + 0] = kHex[(p[i] >> 4) & 0xF];
        out[i * 2 + 1] = kHex[p[i] & 0xF];
    }
    return out;
}
 
}
