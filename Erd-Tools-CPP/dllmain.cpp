// dllmain.cpp : Defines the entry point for the DLL application.
#include "Include/ErdToolsMain.h"

#include <process.h>

namespace {
unsigned __stdcall RunErdTools(void*) {
    CreateHook();
    return 0;
}
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        // The hooks live for the process lifetime. Release the handle immediately
        // so DLL shutdown has no thread object to destroy or wait for.
        const auto thread = _beginthreadex(nullptr, 0, RunErdTools, nullptr, 0, nullptr);
        if (thread == 0) {
            return FALSE;
        }
        CloseHandle(reinterpret_cast<HANDLE>(thread));
    }
    return TRUE;
}

