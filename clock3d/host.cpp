#include <windows.h>
#include <shlobj.h>
#include <wrl.h>
#include <string>
#include <WebView2.h>

using namespace Microsoft::WRL;
ComPtr<ICoreWebView2Controller> controller;
ComPtr<ICoreWebView2> view;
HWND window;

void check(HRESULT result) {
    if (SUCCEEDED(result)) return;
    wchar_t msg[180];
    swprintf_s(msg, L"Could not start Blood Clock 3D (0x%08X). Check the Microsoft Edge WebView2 Runtime.", result);
    MessageBoxW(window, msg, L"Blood Clock 3D", MB_ICONERROR);
    ExitProcess(1);
}

std::wstring resource(int id) {
    auto info = FindResourceW(nullptr, MAKEINTRESOURCEW(id), RT_RCDATA);
    auto data = static_cast<const char*>(LockResource(LoadResource(nullptr, info)));
    int size = SizeofResource(nullptr, info);
    std::wstring text(size, 0);
    int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, data, size, text.data(), size);
    if (!length) check(E_FAIL);
    text.resize(length);
    return text;
}

LRESULT CALLBACK events(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_SIZE && controller) {
        RECT bounds;
        GetClientRect(hwnd, &bounds);
        controller->put_Bounds(bounds);
    }
    if (msg == WM_DESTROY) {
        if (controller) controller->Close();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

HRESULT setup(HRESULT result, ICoreWebView2Controller* created) {
    check(result);
    controller = created;
    check(controller->get_CoreWebView2(&view));
    SendMessageW(window, WM_SIZE, 0, 0);
    ComPtr<ICoreWebView2Settings> settings;
    check(view->get_Settings(&settings));
    settings->put_AreDefaultContextMenusEnabled(FALSE);
    settings->put_AreDevToolsEnabled(FALSE);
    EventRegistrationToken token;
    check(view->add_NavigationCompleted(Callback<ICoreWebView2NavigationCompletedEventHandler>(
        [](ICoreWebView2* sender, ICoreWebView2NavigationCompletedEventArgs* args) -> HRESULT {
            BOOL ok = FALSE;
            args->get_IsSuccess(&ok);
            if (!ok) check(E_FAIL);
            check(sender->ExecuteScript(resource(102).c_str(), nullptr));
            return S_OK;
        }).Get(), &token));
    check(view->NavigateToString(resource(101).c_str()));
    return S_OK;
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    check(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED));
    WNDCLASSW wc{};
    wc.hInstance = instance;
    wc.lpfnWndProc = events;
    wc.lpszClassName = L"BloodClock3D";
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    window = CreateWindowW(wc.lpszClassName, L"Blood Clock 3D", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 880, 800, nullptr, nullptr, instance, nullptr);
    if (!window) check(E_FAIL);
    ShowWindow(window, show);
    PWSTR local;
    check(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &local));
    auto folder = std::wstring(local) + L"\\BloodClock3D";
    CoTaskMemFree(local);
    check(CreateCoreWebView2EnvironmentWithOptions(nullptr, folder.c_str(), nullptr,
        Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
            [](HRESULT hr, ICoreWebView2Environment* env) -> HRESULT {
                check(hr);
                check(env->CreateCoreWebView2Controller(window,
                    Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(setup).Get()));
                return S_OK;
            }).Get()));
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    view.Reset();
    controller.Reset();
    CoUninitialize();
    return 0;
}
