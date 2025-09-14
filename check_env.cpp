#define WIN32_LEAN_AND_MEAN
#include <windows.h>
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
  MessageBoxW(NULL, L"Hello", L"Sanity Test", MB_OK);
  return 0;
}
