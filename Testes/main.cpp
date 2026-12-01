
#include <Windows.h>
#include <d3d11.h>


#include "modulos.h"
#include "imgui_toggle_palette.h"

#include "imgui.h"

#include "backends/imgui_impl_win32.h"
#include "backends/imgui_impl_dx11.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")

#include "imgui_toggle.h"

// DirectX
static ID3D11Device* g_pd3dDevice = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
static IDXGISwapChain* g_pSwapChain = nullptr;
static ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;

// Protótipos
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();

LRESULT WINAPI WndProc(
    HWND hWnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
);

// =====================================================
// MAIN
// =====================================================

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int
)
{
    // Registrar classe da janela
    WNDCLASSEXW wc = {
        sizeof(WNDCLASSEXW),
        CS_CLASSDC,
        WndProc,
        0L,
        0L,
        hInstance,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        L"MeuImGuiClass",
        nullptr
    };

    RegisterClassExW(&wc);

    // Criar janela principal
    HWND hwnd = CreateWindowW(
        wc.lpszClassName,
        L"Client",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_CAPTION,
        100,
        100,
        900,
        600,
        nullptr,
        nullptr,
        wc.hInstance,
        nullptr
    );

    // Inicializar DirectX 11
    if (!CreateDeviceD3D(hwnd))
    {
        CleanupDeviceD3D();
        DestroyWindow(hwnd);
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    // Mostrar janela
    ShowWindow(hwnd, SW_SHOWDEFAULT);
    UpdateWindow(hwnd);

    // Inicializar ImGui
    IMGUI_CHECKVERSION();

    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();

    ImFont* fonteGrande = io.Fonts->AddFontFromFileTTF(
        "C:\\Windows\\Fonts\\arial.ttf",
        24.0f
    );

    (void)io;

    // Tema
    ImGui::StyleColorsDark();
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 9.0f);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.45f, 0.40f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.30f, 0.45f, 0.40f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.30f, 0.40f, 0.40f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.10f, 0.10f, 0.10f, 0.50f));
    



    //as cor dos toggle

    static ImGuiTogglePalette paletaLigado{};
    static ImGuiTogglePalette paletaDesligado{};
    static ImGuiToggleConfig config{};

    paletaLigado.Frame = ImVec4(0.25f, 0.50f, 0.25f, 1.0f);
    paletaLigado.Knob = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);

    paletaDesligado.Frame = ImVec4(0.30f, 0.4f, 0.30f, 1.0f);
    paletaDesligado.Knob = ImVec4(0.8f, 0.8f, 0.8f, 1.0f);

    config.Flags = ImGuiToggleFlags_Animated;
    config.On.Palette = &paletaLigado;
    config.Off.Palette = &paletaDesligado;
	config.AnimationDuration = 0.3f;




    // Backends
    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(
        g_pd3dDevice,
        g_pd3dDeviceContext
    );

    // sla que porra e essaKKKKKKK

    const char* secoes[4] = { "Visual", "Player", "Client", "Misc" };
    int secaoatual;

    // Loop principal
    bool running = true;

    while (running)
    {
        MSG msg;

        while (PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);

            if (msg.message == WM_QUIT)
                running = false;
        }

        if (!running)
            break;

        // Novo frame
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // Area principal sem titulo ou borda, ocupando toda a janela Win32.
        ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::Begin("##AreaPrincipal", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);



        //ImGui::PushFont(fonteGrande);
        ImGui::BeginChild("Sections", ImVec2(150, 0), true);
        //ImGui::PopFont();

        if (ImGui::Button("Visual", ImVec2(130, 60))) {
            secaoatual = 0;

        }




        if (ImGui::Button("Player", ImVec2(130, 60))) {
            secaoatual = 1;

        }
        if (ImGui::Button("Client", ImVec2(130, 60))) {
            secaoatual = 2;

        }
        if (ImGui::Button("Misc", ImVec2(130, 60))) {
            secaoatual = 3;

        }

		ImGui::EndChild();

		ImGui::SameLine();

        ImGui::BeginChild("Modules", ImVec2(0, 0), true);

        

        switch (secaoatual) {

            case 0: 
                ImGui::Toggle("ChinaHat", &chinahat, config);
				ImGui::Toggle("Block Overlay", &blockoverlay, config);
				ImGui::Toggle("Hit Color", &hitcolor, config);
				ImGui::Toggle("Ambient Particles", &ambientparticles, config);
				ImGui::Toggle("Full Bright", &fullbright, config);
                break;


            case 1:
				ImGui::Toggle("Auto Sprint", &autosprint, config);
				ImGui::Toggle("Crystal Optimizer", &crystaloptmizer, config);
				ImGui::Toggle("Anchor Optimizer", &anchoroptimizer, config);
                break;

        }






		ImGui::EndChild();



        ImGui::End();



        

        ImGui::Render();

        const float clear_color[4] = {
            0.10f,
            0.10f,
            0.10f,
            0.50f
        };

        g_pd3dDeviceContext->OMSetRenderTargets(
            1,
            &g_mainRenderTargetView,
            nullptr
        );

        g_pd3dDeviceContext->ClearRenderTargetView(
            g_mainRenderTargetView,
            clear_color
        );

        ImGui_ImplDX11_RenderDrawData(
            ImGui::GetDrawData()
        );

        g_pSwapChain->Present(1, 0);
    }

    // Finalizar ImGui
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    // Finalizar DirectX
    CleanupDeviceD3D();

    DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);

    return 0;
}

// =====================================================
// DIRECTX 11
// =====================================================

bool CreateDeviceD3D(HWND hWnd)
{
    DXGI_SWAP_CHAIN_DESC sd = {};

    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;

    D3D_FEATURE_LEVEL featureLevel;

    const D3D_FEATURE_LEVEL featureLevelArray[] = {
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_0
    };

    HRESULT res = D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        createDeviceFlags,
        featureLevelArray,
        2,
        D3D11_SDK_VERSION,
        &sd,
        &g_pSwapChain,
        &g_pd3dDevice,
        &featureLevel,
        &g_pd3dDeviceContext
    );

    if (FAILED(res))
        return false;

    CreateRenderTarget();

    return true;
}

void CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer = nullptr;

    g_pSwapChain->GetBuffer(
        0,
        IID_PPV_ARGS(&pBackBuffer)
    );

    if (pBackBuffer)
    {
        g_pd3dDevice->CreateRenderTargetView(
            pBackBuffer,
            nullptr,
            &g_mainRenderTargetView
        );

        pBackBuffer->Release();
    }
}

void CleanupRenderTarget()
{
    if (g_mainRenderTargetView)
    {
        g_mainRenderTargetView->Release();
        g_mainRenderTargetView = nullptr;
    }
}

void CleanupDeviceD3D()
{
    CleanupRenderTarget();

    if (g_pSwapChain)
    {
        g_pSwapChain->Release();
        g_pSwapChain = nullptr;
    }

    if (g_pd3dDeviceContext)
    {
        g_pd3dDeviceContext->Release();
        g_pd3dDeviceContext = nullptr;
    }

    if (g_pd3dDevice)
    {
        g_pd3dDevice->Release();
        g_pd3dDevice = nullptr;
    }
}

// =====================================================
// WINDOW PROCEDURE
// =====================================================

extern IMGUI_IMPL_API LRESULT
ImGui_ImplWin32_WndProcHandler(
    HWND hWnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
);

LRESULT WINAPI WndProc(
    HWND hWnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
)
{
    if (ImGui_ImplWin32_WndProcHandler(
        hWnd, msg, wParam, lParam))
    {
        return true;
    }

    switch (msg)
    {
    case WM_SIZE:
        if (g_pd3dDevice != nullptr)
        {
            CleanupRenderTarget();

            if (wParam != SIZE_MINIMIZED)
            {
                g_pSwapChain->ResizeBuffers(
                    0,
                    LOWORD(lParam),
                    HIWORD(lParam),
                    DXGI_FORMAT_UNKNOWN,
                    0
                );

                CreateRenderTarget();
            }
        }
        return 0;

    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU)
            return 0;
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(
        hWnd,
        msg,
        wParam,
        lParam
    );
}
