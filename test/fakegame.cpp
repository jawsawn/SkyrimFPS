// Stand-in for the game: same imports, settings layout, 61 FPS limiter and VSync'd Present.
// Prints: average FPS, frame time deviation, average physics step, whether DirectInput works.
#define WIN32_LEAN_AND_MEAN
#define DIRECTINPUT_VERSION 0x0800
#include <windows.h>
#include <d3d11.h>
#include <dinput.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>

struct FloatSetting { void* vt; float value; const char* name; };
struct BoolSetting { void* vt; bool value; const char* name; };
extern "C" {
    FloatSetting s_fMaxTime = { nullptr, 1 / 60.f, "fMaxTime:HAVOK" };
    FloatSetting s_fMaxTimeComplex = { nullptr, 1 / 30.f, "fMaxTimeComplex:HAVOK" };
    BoolSetting s_bLockFramerate = { nullptr, true, "bLockFramerate:Display" };
    float g_timeMult = 1, g_delta = 0, g_step = 0, g_last = 0;
    int g_flag = 0, g_maxSteps = 3;
    unsigned char g_dummy[64] = {};
    void FakePhysicsTick();
}

static double Seconds() {
    LARGE_INTEGER t, f;
    QueryPerformanceCounter(&t);
    QueryPerformanceFrequency(&f);
    return double(t.QuadPart) / f.QuadPart;
}

int main(int argc, char** argv) {
    const double duration = argc > 1 ? atof(argv[1]) : 4;
    WNDCLASSW wc = {};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"SkyrimFPSTest";
    RegisterClassW(&wc);
    HWND w = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOPMOST, wc.lpszClassName, L"SkyrimFPS test", WS_POPUP, 40, 40, 200, 120, nullptr, nullptr, wc.hInstance, nullptr);
    ShowWindow(w, SW_SHOWNOACTIVATE);

    IDirectInput8W* di = nullptr;
    const HRESULT diHr = DirectInput8Create(wc.hInstance, DIRECTINPUT_VERSION, IID_IDirectInput8W, reinterpret_cast<void**>(&di), nullptr);
    IDirectInputDevice8W* kb = nullptr;
    const bool diOk = SUCCEEDED(diHr) && di && SUCCEEDED(di->CreateDevice(GUID_SysKeyboard, &kb, nullptr));

    DXGI_SWAP_CHAIN_DESC d = {};
    d.BufferDesc = { 200, 120, { 60, 1 }, DXGI_FORMAT_R8G8B8A8_UNORM };
    d.SampleDesc.Count = 1;
    d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    d.BufferCount = 2;
    d.OutputWindow = w;
    d.Windowed = TRUE;
    IDXGISwapChain* sc;
    ID3D11Device* dev;
    ID3D11DeviceContext* ctx;
    if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &d, &sc, &dev, nullptr, &ctx)))
        return puts("no device"), 2;

    double start = 0, last = Seconds(), sum = 0, sumSq = 0, steps = 0;
    int n = 0;
    for (int frame = 0;; ++frame) {
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m);
        FakePhysicsTick();
        while (*static_cast<volatile bool*>(&s_bLockFramerate.value) && Seconds() - last < 0.016393) Sleep(0);
        sc->Present(1, 0);
        const double now = Seconds(), dt = now - last;
        last = now;
        g_delta = static_cast<float>(dt);
        if (frame == 30) start = now;  // skip warm-up
        if (frame <= 30) continue;
        sum += dt; sumSq += dt * dt; steps += g_step; ++n;
        if (now - start > duration) break;
    }
    const double mean = sum / n;
    printf("fps=%.1f deviation_ms=%.2f physics_step_ms=%.2f frame_ms=%.2f dinput=%s\n", 1 / mean,
        sqrt(fmax(0, sumSq / n - mean * mean)) * 1000, steps / n * 1000, mean * 1000, diOk ? "ok" : "FAILED");
    return 0;
}
