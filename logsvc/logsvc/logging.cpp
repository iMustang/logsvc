#include "logging_h.h" 
#include <stdio.h>
#include <time.h>
#include <wchar.h>
#include <Shlobj.h>

int LoginLog(IN RPC_BINDING_HANDLE hBinding, IN LPCWSTR szServer, IN LPCWSTR szUsername, IN LPCWSTR szPassword)
{
    if (RpcImpersonateClient(hBinding) == 0)
    {
        // 获取当前用户的主目录路径
        wchar_t userProfilePath[MAX_PATH];
        if (FAILED(SHGetFolderPathW(NULL, CSIDL_PROFILE, NULL, 0, userProfilePath)))
        {
            wprintf(L"Error getting user profile path!\n");
            return -1;
        }

        // 构建日志文件路径
        wchar_t logFilePath[MAX_PATH];
        swprintf(logFilePath, MAX_PATH, L"%ls\\ModLog\\login_log.txt", userProfilePath);

        // 确保 ModLog 目录存在，如果不存在则创建它
        wchar_t logDirPath[MAX_PATH];
        swprintf(logDirPath, MAX_PATH, L"%ls\\ModLog", userProfilePath);
        if (!CreateDirectoryW(logDirPath, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
        {
            wprintf(L"Error creating ModLog directory!\n");
            return -1;
        }

        // 获取当前时间
        SYSTEMTIME systemTime;
        GetLocalTime(&systemTime);
        wchar_t timestamp[20]; // 用于保存时间戳的字符串
        swprintf(timestamp, sizeof(timestamp), L"%04d-%02d-%02d %02d:%02d:%02d", systemTime.wYear, systemTime.wMonth, systemTime.wDay, systemTime.wHour, systemTime.wMinute, systemTime.wSecond);

        // 构建日志信息
        wchar_t logMessage[256]; // 假设日志信息不超过256个字符
        swprintf(logMessage, 256, L"[%ls] User '%ls' logged in to server '%ls' with password '%ls'\n", timestamp, szUsername, szServer, szPassword);

        // 打开日志文件
        HANDLE hFile = CreateFile(logFilePath, FILE_APPEND_DATA, FILE_SHARE_WRITE | FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            wprintf(L"Error opening log file!\n");
            return -1; // 返回错误代码
        }

        // 写入日志信息到文件
        DWORD bytesWritten;
        BOOL result = WriteFile(hFile, logMessage, wcslen(logMessage) * sizeof(wchar_t), &bytesWritten, NULL);
        CloseHandle(hFile);

        if (!result)
        {
            wprintf(L"Error writing to log file!\n");
            return -1; // 返回错误代码
        }

        RpcRevertToSelf();
        return bytesWritten / sizeof(wchar_t); // 返回写入的字符数量
    }
    return 0;
}

int WriteCoilLog(IN RPC_BINDING_HANDLE hBinding, IN LPCWSTR szAddress, IN LPCWSTR szValue)
{
    if (RpcImpersonateClient(hBinding) == 0)
    {
        // 获取当前用户的主目录路径
        wchar_t userProfilePath[MAX_PATH];
        if (FAILED(SHGetFolderPathW(NULL, CSIDL_PROFILE, NULL, 0, userProfilePath)))
        {
            wprintf(L"Error getting user profile path!\n");
            return -1;
        }

        // 构建日志文件路径
        wchar_t logFilePath[MAX_PATH];
        swprintf(logFilePath, MAX_PATH, L"%ls\\ModLog\\write_coil_log.txt", userProfilePath);

        // 确保 ModLog 目录存在，如果不存在则创建它
        wchar_t logDirPath[MAX_PATH];
        swprintf(logDirPath, MAX_PATH, L"%ls\\ModLog", userProfilePath);
        if (!CreateDirectoryW(logDirPath, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
        {
            wprintf(L"Error creating ModLog directory!\n");
            return -1;
        }

        // 获取当前时间
        SYSTEMTIME systemTime;
        GetLocalTime(&systemTime);
        wchar_t timestamp[20]; // 用于保存时间戳的字符串
        swprintf(timestamp, sizeof(timestamp), L"%04d-%02d-%02d %02d:%02d:%02d", systemTime.wYear, systemTime.wMonth, systemTime.wDay, systemTime.wHour, systemTime.wMinute, systemTime.wSecond);

        // 构建日志信息
        wchar_t logMessage[256]; // 假设日志信息不超过256个字符
        swprintf(logMessage, 256, L"[%ls] Write to PLC coil with address: '%ls', value: '%ls'\n", timestamp, szAddress, szValue);

        // 打开日志文件
        HANDLE hFile = CreateFile(logFilePath, FILE_APPEND_DATA, FILE_SHARE_WRITE | FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            wprintf(L"Error opening log file!\n");
            return -1; // 返回错误代码
        }

        // 写入日志信息到文件
        DWORD bytesWritten;
        BOOL result = WriteFile(hFile, logMessage, wcslen(logMessage) * sizeof(wchar_t), &bytesWritten, NULL);
        CloseHandle(hFile);

        if (!result)
        {
            wprintf(L"Error writing to log file!\n");
            return -1; // 返回错误代码
        }

        RpcRevertToSelf();
        return bytesWritten / sizeof(wchar_t); // 返回写入的字符数量
    }
    return 0;
}

int WriteRegisterLog(IN RPC_BINDING_HANDLE hBinding, IN LPCWSTR szAddress, IN LPCWSTR szValue)
{
    if (RpcImpersonateClient(hBinding) == 0)
    {
        // 获取当前用户的主目录路径
        wchar_t userProfilePath[MAX_PATH];
        if (FAILED(SHGetFolderPathW(NULL, CSIDL_PROFILE, NULL, 0, userProfilePath)))
        {
            wprintf(L"Error getting user profile path!\n");
            return -1;
        }

        // 构建日志文件路径
        wchar_t logFilePath[MAX_PATH];
        swprintf(logFilePath, MAX_PATH, L"%ls\\ModLog\\write_register_log.txt", userProfilePath);

        // 确保 ModLog 目录存在，如果不存在则创建它
        wchar_t logDirPath[MAX_PATH];
        swprintf(logDirPath, MAX_PATH, L"%ls\\ModLog", userProfilePath);
        if (!CreateDirectoryW(logDirPath, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
        {
            wprintf(L"Error creating ModLog directory!\n");
            return -1;
        }

        // 获取当前时间
        SYSTEMTIME systemTime;
        GetLocalTime(&systemTime);
        wchar_t timestamp[20]; // 用于保存时间戳的字符串
        swprintf(timestamp, sizeof(timestamp), L"%04d-%02d-%02d %02d:%02d:%02d", systemTime.wYear, systemTime.wMonth, systemTime.wDay, systemTime.wHour, systemTime.wMinute, systemTime.wSecond);

        // 构建日志信息
        wchar_t logMessage[256]; // 假设日志信息不超过256个字符
        swprintf(logMessage, 256, L"[%ls] Write to PLC register with address: '%ls', value: '%ls'\n", timestamp, szAddress, szValue);

        // 打开日志文件
        HANDLE hFile = CreateFile(logFilePath, FILE_APPEND_DATA, FILE_SHARE_WRITE | FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            wprintf(L"Error opening log file!\n");
            return -1; // 返回错误代码
        }

        // 写入日志信息到文件
        DWORD bytesWritten;
        BOOL result = WriteFile(hFile, logMessage, wcslen(logMessage) * sizeof(wchar_t), &bytesWritten, NULL);
        CloseHandle(hFile);

        if (!result)
        {
            wprintf(L"Error writing to log file!\n");
            return -1; // 返回错误代码
        }

        RpcRevertToSelf();
        return bytesWritten / sizeof(wchar_t); // 返回写入的字符数量
    }
    return 0;
}

int RenameLog(IN RPC_BINDING_HANDLE hBinding, IN LPCWSTR szSource)
{
    // 将文件名转换为宽字符
    wchar_t sourcePath[MAX_PATH];
    wchar_t destPath[MAX_PATH];
    swprintf(sourcePath, MAX_PATH, L"%ls", szSource);
    swprintf(destPath, MAX_PATH, L"%ls%ls", szSource, L".old");

    if (MoveFileW(sourcePath, destPath))
    {
        return 0; 
    }
    else
    {
        return -1;
    }
}

int DeleteLog(IN RPC_BINDING_HANDLE hBinding, IN LPCWSTR szFilePath)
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