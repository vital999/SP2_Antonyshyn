// ЛР2, варіант 1: список усіх користувачів ОС Windows (NetUserEnum),
// результат виводиться у вікні MessageBox.
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <lm.h>
#include <string>

#pragma comment(lib, "netapi32.lib")
#pragma comment(lib, "user32.lib")

static const wchar_t* PrivilegeName(DWORD priv)
{
    switch (priv)
    {
    case USER_PRIV_ADMIN: return L"адміністратор";
    case USER_PRIV_USER:  return L"користувач";
    case USER_PRIV_GUEST: return L"гість";
    default:              return L"невідомо";
    }
}

int wmain()
{
    // Ім'я комп'ютера - для заголовка списку.
    wchar_t computer[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD computerSize = ARRAYSIZE(computer);
    if (!GetComputerNameW(computer, &computerSize))
        lstrcpyW(computer, L"(невідомо)");

    std::wstring text = L"Комп'ютер: ";
    text += computer;
    text += L"\n\n";

    LPUSER_INFO_1 users = nullptr;   // масив USER_INFO_1, виділений системою
    DWORD entriesRead = 0;           // кількість записів у поточній порції
    DWORD totalEntries = 0;          // загальна кількість записів
    DWORD resumeHandle = 0;          // позиція для продовження переліку
    NET_API_STATUS status;
    int count = 0;

    do
    {
        status = NetUserEnum(
            nullptr,                 // servername: NULL - локальний комп'ютер
            1,                       // level: структура USER_INFO_1
            FILTER_NORMAL_ACCOUNT,   // filter: звичайні облікові записи користувачів
            (LPBYTE*)&users,         // bufptr: адреса вказівника на буфер з результатом
            MAX_PREFERRED_LENGTH,    // prefmaxlen: система сама визначає розмір буфера
            &entriesRead,            // entriesread
            &totalEntries,           // totalentries
            &resumeHandle);          // resume_handle

        if ((status == NERR_Success || status == ERROR_MORE_DATA) && users != nullptr)
        {
            for (DWORD i = 0; i < entriesRead; ++i)
            {
                ++count;
                text += std::to_wstring(count) + L". " + users[i].usri1_name +
                        L"  -  " + PrivilegeName(users[i].usri1_priv);
                if (users[i].usri1_flags & UF_ACCOUNTDISABLE)
                    text += L" (вимкнений)";
                text += L"\n";
            }
        }

        if (users != nullptr)
        {
            NetApiBufferFree(users); // буфер звільняється функцією NetApi
            users = nullptr;
        }
    } while (status == ERROR_MORE_DATA);

    if (status != NERR_Success)
    {
        wchar_t message[128];
        wsprintfW(message, L"Помилка NetUserEnum, код %lu", status);
        MessageBoxW(nullptr, message, L"Помилка", MB_OK | MB_ICONERROR);
        return 1;
    }

    text += L"\nУсього облікових записів: " + std::to_wstring(count);
    MessageBoxW(
        nullptr,                         // hWnd: вікно без власника
        text.c_str(),                    // lpText: текст повідомлення
        L"Користувачі ОС Windows",       // lpCaption: заголовок вікна
        MB_OK | MB_ICONINFORMATION);     // uType: кнопка OK та значок інформації
    return 0;
}
