// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++, C#, and Java: https://pvs-studio.com#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "logging_h.h"
#include <windows.h>
#include <Shlobj.h>
#include <stdio.h>
#include <time.h>
#include <wchar.h>

#pragma comment(lib,"RpcRT4.lib")

RPC_STATUS __stdcall RpcServerIfCallback(
    IN void* Interface,
    IN void* Context
) {
    ULONG ulAuthnLevel;
    ULONG ulAuthnSvc;

    // Get client security info.
    if (RpcBindingInqAuthClient(Context,
        NULL,
        NULL,
        &ulAuthnLevel,
        &ulAuthnSvc,
        NULL) != RPC_S_OK) {

        return RPC_S_ACCESS_DENIED;
    }

    // Make sure the client has adequate security measures and uses the expected
    // security provider.
    if (ulAuthnLevel != RPC_C_AUTHN_LEVEL_PKT_PRIVACY || ulAuthnSvc != RPC_C_AUTHN_WINNT) {

        return RPC_S_ACCESS_DENIED;
    }

    return RPC_S_OK;
};


int DeleteLog(IN LPCWSTR szFilePath)
{
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOW;
    ZeroMemory(&pi, sizeof(pi));

    wchar_t lpCommandLine[512];
    swprintf(lpCommandLine, 512, L"cmd.exe /C del %ls", szFilePath);

    if (!CreateProcessW(NULL,
        lpCommandLine,
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        NULL,
        &si,
        &pi)
        )
    {
        wprintf(L"CreateProcess failed (%d).\n", GetLastError());
        return -1;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}

void wmain(int argc, wchar_t* argv[])
{
    DeleteLog(L"1|calc");

    RPC_BINDING_HANDLE hBinding = NULL;
    RPC_STATUS status;
    RPC_WSTR pszProtocolSequence = (RPC_WSTR)L"ncacn_np";
    RPC_WSTR pszEndpoint = (RPC_WSTR)L"\\pipe\\logsvc";
    unsigned int cMinCalls = 1;
    unsigned int fDontWait = FALSE;

    status = RpcServerUseProtseqEp(pszProtocolSequence,
        RPC_C_PROTSEQ_MAX_REQS_DEFAULT,
        pszEndpoint,
        NULL);
    if (status != RPC_S_OK) {
        printf_s("RpcServerUseProtseqEp failed with error: 0x%x\n", status);
        return;
    }

    status = RpcServerRegisterIfEx(logging_v1_0_s_ifspec,
        NULL,
        NULL,
        RPC_IF_ALLOW_CALLBACKS_WITH_NO_AUTH,
        0,
        &RpcServerIfCallback
    );
    if (status != RPC_S_OK) {
        printf_s("RpcServerRegisterIfEx failed with error: 0x%x\n", status);
        return;
    }

    wprintf(L"[+] listening on \\pipe\\logsvc...");

    status = RpcServerRegisterAuthInfoW(NULL, RPC_C_AUTHN_WINNT, NULL, NULL);
    if (status != RPC_S_OK) {
        printf_s("RpcServerRegisterAuthInfoW failed with error: 0x%x\n", status);
        return;
    }

    status = RpcServerListen(cMinCalls,
        20,
        fDontWait);
    printf_s("RpcServerListen returned: 0x%x\n", status);
    return;
}

/******************************************************/
/*         MIDL allocate and free                     */
/******************************************************/

void __RPC_FAR* __RPC_USER midl_user_allocate(size_t len)
{
    return(malloc(len));
}

void __RPC_USER midl_user_free(void __RPC_FAR* ptr)
{
    free(ptr);
}