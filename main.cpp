#include <iostream>
#include <opencv2/opencv.hpp>
#include "lzw.h"
#include "huffman.h"
#include "utils.h"

using namespace std;
using namespace cv;

int main(int argc, char* argv[]) {

    if (argc < 4) {
        cout << "./compress -c input.png output.bin\n";
        cout << "./compress -d input.bin output.png [original.png]\n";
        return 0;
    }

    string mode = argv[1];

    if (mode == "-c") {

        Mat image = imread(argv[2], IMREAD_COLOR);

        vector<int> data = imageToVector(image);

        vector<int> lzw = lzw_encode(data);

        Huffman h;
        vector<bool> bits = h.encode(lzw);

        writeBinary(argv[3], image, bits, h.freq);

        long original = data.size();
        long compressed = bits.size() / 8;

        cout << "Original Size: " << original << " bytes\n";
        cout << "Compressed Size: " << compressed << " bytes\n";
        cout << "Compression Ratio: " << (double)compressed / original << "\n";
        cout << "Compression done\n";
    }

    else if (mode == "-d") {

        Mat meta;
        vector<bool> bits;
        map<int,int> freq;

        readBinary(argv[2], meta, bits, freq);

        Huffman h;
        h.buildTree(freq);

        vector<int> lzw = h.decode(bits);

        vector<int> pixels = lzw_decode(lzw);

        Mat img = vectorToImage(pixels, meta);

        imwrite(argv[3], img);

        cout << "Decompressed Size: " << pixels.size() << " bytes\n";

        if (argc == 5) {
            Mat original = imread(argv[4]);
            double psnr = calculatePSNR(original, img);

            if (isinf(psnr))
                cout << "PSNR: Infinity (Lossless)\n";
            else
                cout << "PSNR: " << psnr << " dB\n";
        }

        cout << "Decompression done\n";
    }

    return 0;
}