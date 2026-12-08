#include <iostream>
#include
#include <windows.h>

using namespace std;
using namespace cv;

void Click(int x, int y) // face click la coordonatele date
{
    SetCursorPos(x, y);                            // seteaza cursorul
    mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0); // apasa
    mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);   // da drumul la click
}

Mat CaptureScreen()
{
    HDC hScreen = GetDC(NULL); // selecteaza tot ecranul
    // coords la coltul stang sus //diferenta inre colturi
    int x = 5, y = 200, width = 950, heigth = 824;                    // datele mele
    HDC hMemory = CreateCompatibleDC(hScreen);                        // variabila pentru memorie
    HBITMAP hBitmap = CreateCompatibleBitmap(hScreen, widht, heigth); // bitmap

    SelectObject(hMemory, hBit map);                              // selecteaza imaginea
    BitBlt(hMemory, 0, 0, width, heigth, hScreen, 0, 0, SRCCOPY); // copie imaginea in bitmap

    Mat screen(heigth, width, CV_8UC4);
    GetBitmapBits(hBitmap, width * height * 4, screen.data);

    //  0,0          1919, 0
    //  0, 1079      1919,1079   --Screen

    // 5,200       955, 200
    // 5,1024       955, 1024   --Game screen
    //      BitBlt(hMemoryDC, 0, 0, width, height, hScreenDC, 0, 0, SRCCOPY);

    //     Mat screen(height, width, CV_8UC4);
    //     GetBitmapBits(hBitmap, width * height * 4, screen.data);

    //     DeleteObject(hBitmap);
    //     DeleteDC(hMemoryDC);
    //     ReleaseDC(NULL, hScreenDC);

    //     cvtColor(screen, screen, COLOR_BGRA2BGR);
    //     return screen;
    // }

    // bool detectTile(Mat& image, Rect roi) {
    //     Mat roiImage = image(roi);
    //     cvtColor(roiImage, roiImage, COLOR_BGR2GRAY);
    //     threshold(roiImage, roiImage, 50, 255, THRESH_BINARY); // Ajustează pragul pentru plăcuțe negre
    //     return countNonZero(roiImage) < (roi.width * roi.height * 0.5); // Verifică dacă e negru
    // }
}

// bool IsPixelBlack(int x, int y) {
//     // Get the device context for the screen
//     HDC hScreenDC = GetDC(NULL);
//     // Get the color of the pixel at (x, y)
//     COLORREF pixelColor = GetPixel(hScreenDC, x, y);
//     // Release the device context
//     ReleaseDC(NULL, hScreenDC);
//     // Extract RGB components
//     int r = GetRValue(pixelColor);
//     int g = GetGValue(pixelColor);
//     int b = GetBValue(pixelColor);
//     // Check if the pixel is black (or very dark, RGB < 40)
//     return (r < 40 && g < 40 && b < 40);
// }

int main()
{
    POINT point;

    // while (true)
    // {
    //     if (GetCursorPos(&point))
    //     {
    //         cout << point.x << " ," << point.y << endl;
    //     }
    // }

    return 0;
}