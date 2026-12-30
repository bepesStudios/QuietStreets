// QuietStreets - VISE plugin
//
// Silences a fixed set of repeated background voice lines. No settings, keys or
// files. The hooked function (ped, request) -> bool picks the recording to play;
// "false" is its normal answer for "no line available", given before any audio
// is loaded.
#include <vise.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
struct Line { uint32_t voice, type, number; };
constexpr Line kMuted[] = {
    {0xB4EDC438, 0x499878C1, 1},   // same voice as the two below
    {0xB4EDC438, 0x499878C1, 3},   // air conditioning complaint
    {0xB4EDC438, 0x499878C1, 4},   // heat and noise complaint
    {0xCDDFA196, 0x499878C1, 1},   // parking question
    {0xD0CEF586, 0x499878C1, 1},   // "get in the car"
    {0xD0CEF586, 0x499878C1, 3},   // "tickets for tomorrow"
};
constexpr uint8_t kStart[] = {0x41,0x57,0x41,0x56,0x41,0x55,0x41,0x54,0x56,0x57,0x55,0x53,0x48,0x81,0xEC,0xE8,0,0,0};

using PickFn = uint8_t(void*, const uint8_t*);
PickFn* g_pick;

uint8_t on_pick(void* ped, const uint8_t* req) {
    const uint8_t ok = g_pick(ped, req);
    if (!ok || !req) return ok;
    Line l;
    std::memcpy(&l.voice, req + 0x118, 4);
    std::memcpy(&l.type, req + 0x130, 4);
    std::memcpy(&l.number, req + 0x154, 4);
    for (const Line& m : kMuted) if (m.voice == l.voice && m.type == l.type && m.number == l.number) return 0;
    return ok;
}
vise_str_view_t sv(const char* s) { return {s, std::strlen(s)}; }
} // namespace

VISE_PLUGIN_ENTRY(const vise_host_api_v1* host, vise_plugin_info_v1* info) {
    if (!host || !info || host->abi_major != VISE_ABI_MAJOR || host->abi_minor < 6 ||
        host->size < offsetof(vise_host_api_v1, unregister_hook) + sizeof(void*))
        return VISE_ERR_ABI_MISMATCH;
    info->size = sizeof *info; info->abi_major = VISE_ABI_MAJOR; info->abi_minor = 6;
    info->name = sv("QuietStreets"); info->version = sv("1.0.0"); info->author = sv("meez");
    vise_hook_desc_v1 d{};
    d.size = sizeof d; d.target_rva = 0x02A9CD10; d.detour = (void*)&on_pick; d.original = (void**)&g_pick;
    d.expected = kStart; d.expected_len = sizeof kStart;
    vise_handle_t h{};
    const bool on = host->register_hook(host->ctx, &d, &h) == VISE_OK;
    host->log(host->ctx, on ? VISE_LOG_INFO : VISE_LOG_WARN, sv(on ? "QuietStreets: active" : "QuietStreets: could not hook the game, doing nothing"));
    return VISE_OK;
}
VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1*) {}
