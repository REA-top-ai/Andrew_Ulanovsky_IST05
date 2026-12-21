#pragma once

struct Pixel
{
    unsigned char R;
    unsigned char G;
    unsigned char B;
    double Y;
};

class Bitmap
{
public:
    int width = 0;
    int height = 0;

    explicit Bitmap(const char* path);
    ~Bitmap() noexcept;
    Pixel GetPixel(int x, int y) const;

private:
    Pixel* pixels = nullptr;
    bool Load(const char* path);
};