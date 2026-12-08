#include <opencv2/opencv.hpp>
#include <windows.h>
#include <vector>
#include <iostream>

using namespace cv;
using namespace std;

// Funcție pentru capturarea ferestrei jocului
Mat captureScreen() {
    // Definim coordonatele și dimensiunile ferestrei jocului
    int x = 5, y = 200, width = 950, height = 824;

    // Obținem contextul grafic al ecranului
    HDC hScreenDC = GetDC(NULL);
    HDC hMemoryDC = CreateCompatibleDC(hScreenDC);
    HBITMAP hBitmap = CreateCompatibleBitmap(hScreenDC, width, height);
    SelectObject(hMemoryDC, hBitmap);

    // Copiem imaginea ferestrei jocului în bitmap
    BitBlt(hMemoryDC, 0, 0, width, height, hScreenDC, x, y, SRCCOPY);

    // Creăm un obiect Mat pentru a stoca imaginea
    Mat screen(height, width, CV_8UC4);
    GetBitmapBits(hBitmap, width * height * 4, screen.data);

    // Eliberăm resursele
    DeleteObject(hBitmap);
    DeleteDC(hMemoryDC);
    ReleaseDC(NULL, hScreenDC);

    // Convertim imaginea din BGRA în BGR
    cvtColor(screen, screen, COLOR_BGRA2BGR);
    return screen;
}

// Funcție pentru simularea unui click de mouse
void clickMouse(int x, int y) {
    SetCursorPos(x, y);
    mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
    mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
}

// Funcție pentru detectarea unei plăcuțe negre într-o regiune de interes (ROI)
bool detectTile(Mat& image, Rect roi) {
    // Extragem regiunea de interes din imagine
    Mat roiImage = image(roi);

    // Convertim în tonuri de gri
    cvtColor(roiImage, roiImage, COLOR_BGR2GRAY);

    // Aplicăm un prag pentru a detecta plăcuțele negre
    threshold(roiImage, roiImage, 50, 255, THRESH_BINARY);

    // Verificăm dacă regiunea conține suficiente pixeli negri (plăcuță)
    return countNonZero(roiImage) < (roi.width * roi.height * 0.5);
}

int main() {
    // Definim regiunile de interes pentru cele 4 coloane
    // Presupunem că fereastra de 950 pixeli lățime este împărțită în 4 coloane
    // Fiecare coloană are ~237 pixeli lățime (950 / 4)
    // Verificăm plăcuțele în partea de jos a ferestrei (y=624, height=200)
    vector<Rect> columns = {
        Rect(5, 624, 237, 200),   // Coloana 1
        Rect(242, 624, 237, 200), // Coloana 2
        Rect(479, 624, 237, 200), // Coloana 3
        Rect(716, 624, 234, 200)  // Coloana 4 (ultima ajustată pentru a acoperi 950)
    };

    cout << "Botul rulează. Apasă ESC pentru a opri." << endl;

    // Bucla principală
    while (true) {
        // Capturăm fereastra jocului
        Mat screen = captureScreen();

        // Verificăm fiecare coloană pentru plăcuțe
        for (int i = 0; i < columns.size(); i++) {
            if (detectTile(screen, columns[i])) {
                // Calculăm centrul regiunii pentru click
                int clickX = columns[i].x + columns[i].width / 2;
                int clickY = columns[i].y + columns[i].height / 2;
                clickMouse(clickX, clickY);
                Sleep(10); // Întârziere pentru a evita click-uri multiple
            }
        }

        // Salvăm o captură pentru debugging (opțional, comentează după testare)
        // imwrite("screen.png", screen);

        // Oprim botul dacă se apasă tasta ESC
        if (GetAsyncKeyState(VK_ESCAPE)) {
            cout << "Botul a fost oprit." << endl;
            break;
        }

        // Controlăm viteza buclei
        Sleep(30);
    }

    return 0;
}