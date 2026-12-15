#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include <cwchar>
#include <vector>

namespace xyz {
// A hint for the manual picker only. Reader still verifies the loaded title.
inline bool gameHost(const wchar_t* name) {
    for(auto exe:{L"larp.exe",L"larp-znver5.exe",L"larp-bench.exe",L"larp-diag.exe",L"vodka.exe"})
        if(!_wcsicmp(name,exe)) return true;
    return false;
}

inline std::vector<DWORD> gameHosts() {
    std::vector<DWORD> hosts;
    HANDLE snapshot=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if(snapshot==INVALID_HANDLE_VALUE) return hosts;
    PROCESSENTRY32W entry{sizeof(entry)};
    if(Process32FirstW(snapshot,&entry)) do {
        if(gameHost(entry.szExeFile)) hosts.push_back(entry.th32ProcessID);
    } while(Process32NextW(snapshot,&entry));
    CloseHandle(snapshot);
    return hosts;
}

struct WindowHint {
    int best=0,selected=-1;
    void consider(int index,bool host,const wchar_t* title) {
        // Prefer game hosts over unrelated windows with similar titles.
        // Retain the original Americas fallback for renamed executables.
        const int rank=host?2:(!_wcsnicmp(title,L"Americas",8)?1:0);
        if(rank>best) {best=rank;selected=index;}
        else if(rank==best) selected=-1; // Ambiguous. Let the user choose.
    }
};
}
