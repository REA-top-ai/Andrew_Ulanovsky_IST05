#include <exception>
#include <iostream>
#include "Bitmap.h"

using namespace std;

int main(int argc, char** argv)
{
    const char* path = argc > 1 ? argv[1] : "image.bmp";

    try
    {
        Bitmap image(path);


        Pixel leftBottom = image.GetPixel(0, 0);
        Pixel rightBottom = image.GetPixel(image.width - 1, 0);
        Pixel leftTop = image.GetPixel(0, image.height - 1);
        Pixel rightTop = image.GetPixel(image.width - 1, image.height - 1);

        cout << "Левый нижний: R: " << static_cast<int>(leftBottom.R) << " G: " << static_cast<int>(leftBottom.G) << " B: " << static_cast<int>(leftBottom.B) << '\n';
        cout << "Правый нижний: R: " << static_cast<int>(rightBottom.R) << " G: " << static_cast<int>(rightBottom.G) << " B: " << static_cast<int>(rightBottom.B) << '\n';
        cout << "Левый верхний: R: " << static_cast<int>(leftTop.R) << " G: " << static_cast<int>(leftTop.G) << " B: " << static_cast<int>(leftTop.B) << '\n';
        cout << "Правый верхний: R: " << static_cast<int>(rightTop.R) << " G: " << static_cast<int>(rightTop.G) << " B: " << static_cast<int>(rightTop.B) << '\n';
    }
    catch (const exception& error)
    {
        cout << "Ошибка: " << error.what() << '\n';
        return 1;
    }

    return 0;
}