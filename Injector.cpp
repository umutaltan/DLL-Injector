#include <windows.h>  // Windows API işlevlerini kullanmak için
#include <stdio.h>    // printf işlevi için

// Hedef işlem için handle
HANDLE hProcess;
// kernel32.dll modülünün handle’ı
HMODULE hKernel32 = NULL;
// Hedef işlemde ayrılan bellek adresi
PVOID rBuffer;
// Hedef işlem PID’si
DWORD PID = 0;
// Enjekte edilecek DLL’in tam dosya yolu (wide‐char)
wchar_t dllPath[] = L"C:\\Users\\ualtn\\OneDrive\\Masaüstü\\dll-injector\\InjectedDLL.dll";
// dllPath dizisinin byte cinsinden uzunluğu
size_t dllPathSize = sizeof(dllPath);

int main(int argc, char* argv[]) {
    // 1) PID argümanı verilmiş mi kontrol et
    if (argc < 2) {
        printf("HATALI KULLANIM - Injector.exe <PID>");
        return 1;
    }

    // 2) Komut satırından gelen PID’i al
    PID = atoi(argv[1]);

    // 3) Hedef işlemi PROCESS_ALL_ACCESS izniyle aç
    hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, PID);

    // 4) Hedef işlem adres alanında dllPathSize kadar bellek ayır
    rBuffer = VirtualAllocEx(hProcess, NULL, dllPathSize, (MEM_COMMIT | MEM_RESERVE), PAGE_READWRITE);

    // 5) Ayrılan belleğe DLL yolunu yaz
    WriteProcessMemory(hProcess, rBuffer, dllPath, dllPathSize, NULL);

    // 6) kernel32.dll modülünün handle’ını edin
    hKernel32 = GetModuleHandleW(L"Kernel32");

    // 7) LoadLibraryW fonksiyonunun adresini al
    LPTHREAD_START_ROUTINE routine = (LPTHREAD_START_ROUTINE)GetProcAddress(hKernel32, "LoadLibraryW");

    // 8) Hedef işlemde remote thread oluştur ve DLL’i yükle
    CreateRemoteThread(hProcess, NULL, 0, routine, rBuffer, 0, NULL);

    // 9) İşlem handle’ını kapat
    CloseHandle(hProcess);

    return 0;
}
