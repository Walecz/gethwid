#include <iostream>
#include <Windows.h>
#include <string>
#include <sddl.h>

std::string GetHWID() {
    HANDLE hToken = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken))
        return "Windows ERROR";

    DWORD dwSize = 0;
    GetTokenInformation(hToken, TokenUser, nullptr, 0, &dwSize);

    TOKEN_USER* pTokenUser = (TOKEN_USER*)malloc(dwSize);
    if (!pTokenUser) {
        CloseHandle(hToken);
        return "SID ERROR";
    }

    if (!GetTokenInformation(hToken, TokenUser, pTokenUser, dwSize, &dwSize)) {
        free(pTokenUser);
        CloseHandle(hToken);
        return "SID ERROR";
    }

    LPWSTR szSID = nullptr;
    std::string sidStr;

    if (ConvertSidToStringSidW(pTokenUser->User.Sid, &szSID)) {
        int size = WideCharToMultiByte(CP_ACP, 0, szSID, -1, NULL, 0, NULL, NULL);
        char* buffer = new char[size];
        WideCharToMultiByte(CP_ACP, 0, szSID, -1, buffer, size, NULL, NULL);
        sidStr = buffer;
        delete[] buffer;
        LocalFree(szSID);
    }
    else sidStr = "SID ERROR";

    free(pTokenUser);
    CloseHandle(hToken);
    return sidStr;
}

int main()
{
    std::cout << GetHWID() << std::endl;
    std::cin.get();
    return 0;
}