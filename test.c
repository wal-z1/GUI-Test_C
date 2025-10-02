#include <windows.h>

// Window procedure - handles messages sent to our window
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  switch (uMsg)
  {
  case WM_DESTROY:
    PostQuitMessage(0); // Signal the application to terminate
    return 0;
  }

  // Let Windows handle any messages we don't process
  return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// Application entry point
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow)
{
  const char CLASS_NAME[] = "SampleWindowClass";

  // Register window class
  WNDCLASS wc = {
      .lpfnWndProc = WindowProc,  // Our window procedure
      .hInstance = hInstance,     // Application instance handle
      .lpszClassName = CLASS_NAME // Class name for window creation
  };

  RegisterClass(&wc);

  // Create the window
  HWND hwnd = CreateWindowEx(
      0,                   // Extended window style
      CLASS_NAME,          // Window class name
      "My Win32 Window",   // Window title
      WS_OVERLAPPEDWINDOW, // Window style (standard window)
      CW_USEDEFAULT,       // Default x position
      CW_USEDEFAULT,       // Default y position
      500,                 // Width
      300,                 // Height
      NULL,                // Parent window
      NULL,                // Menu handle
      hInstance,           // Application instance
      NULL                 // Additional creation data
  );

  // Display the window
  ShowWindow(hwnd, nCmdShow);

  // Main message loop
  MSG msg;
  while (GetMessage(&msg, NULL, 0, 0))
  {
    TranslateMessage(&msg); // Process keyboard input
    DispatchMessage(&msg);  // Send message to window procedure
  }

  return 0;
}