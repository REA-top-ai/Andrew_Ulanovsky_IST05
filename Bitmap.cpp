#include "Bitmap.h"
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <iostream>

using namespace std;

Bitmap::Bitmap(const char* path)
{
    if (!Load(path))
        throw runtime_error("Не удалось загрузить BMP");
}

Bitmap::~Bitmap() noexcept
{
    delete[] pixels;
}

bool Bitmap::Load(const char* path)
{
    ifstream file(path, ios::binary);
    unsigned char header[54];

    file.read(reinterpret_cast<char*>(header), sizeof(header));
    if (!file || header[0] != 'B' || header[1] != 'M')
        return false;

    unsigned int dataOffset;
    int imageWidth, imageHeight;
    unsigned short bitsPerPixel;

    memcpy(&dataOffset, header + 10, sizeof(dataOffset));
    memcpy(&imageWidth, header + 18, sizeof(imageWidth));
    memcpy(&imageHeight, header + 22, sizeof(imageHeight));
    memcpy(&bitsPerPixel, header + 28, sizeof(bitsPerPixel));

    if (imageWidth <= 0 || imageHeight <= 0 || bitsPerPixel != 24)
        return false;

    file.seekg(dataOffset, ios::beg);
    if (!file)
        return false;

    Pixel* loaded = new Pixel[imageWidth * imageHeight];
    int padding = (4 - (imageWidth * 3) % 4) % 4;

    for (int y = 0; y < imageHeight; ++y)
    {
        for (int x = 0; x < imageWidth; ++x)
        {
            unsigned char bgr[3];
            file.read(reinterpret_cast<char*>(bgr), 3);

            if (!file)
            {
                delete[] loaded;
                return false;
            }

            loaded[y * imageWidth + x] = {
                bgr[2],
                bgr[1],
                bgr[0],
                0.2126 * bgr[2] + 0.7152 * bgr[1] + 0.0722 * bgr[0]
            };
        }

        file.ignore(padding);
        if (!file)
        {
            delete[] loaded;
            return false;
        }
    }

    width = imageWidth;
    height = imageHeight;
    pixels = loaded;

    cout << "Заголовок BMP:\n";
    cout << "Сигнатура: " << header[0] << header[1] << '\n';

    unsigned int value;
    memcpy(&value, header + 2, 4);
    cout << "Размер файла: " << value << '\n';
    cout << "Начало пикселей: " << dataOffset << '\n';
    memcpy(&value, header + 14, 4);
    cout << "Размер информационного заголовка: " << value << '\n';
    cout << "Ширина: " << width << '\n';
    cout << "Высота: " << height << '\n';

    unsigned short planes;
    memcpy(&planes, header + 26, 2);
    cout << "Плоскости: " << planes << '\n';
    cout << "Бит на пиксель: " << bitsPerPixel << '\n';

    memcpy(&value, header + 30, 4);
    cout << "Сжатие: " << value << '\n';
    memcpy(&value, header + 34, 4);
    cout << "Размер изображения: " << value << '\n';
    memcpy(&value, header + 38, 4);
    cout << "Горизонтальное разрешение: " << value << '\n';
    memcpy(&value, header + 42, 4);
    cout << "Вертикальное разрешение: " << value << '\n';
    memcpy(&value, header + 46, 4);
    cout << "Использовано цветов: " << value << '\n';
    memcpy(&value, header + 50, 4);
    cout << "Важных цветов: " << value << '\n';

    return true;
}

Pixel Bitmap::GetPixel(int x, int y) const
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        throw out_of_range("Пиксель вне изображения");

    return pixels[y * width + x];
}