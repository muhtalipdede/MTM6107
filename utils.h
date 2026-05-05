#pragma once
#include <opencv2/opencv.hpp>
#include <fstream>
#include <vector>
#include <map>

using namespace std;
using namespace cv;

vector<int> imageToVector(const Mat& img) {
    vector<int> data;

    for (int i = 0; i < img.rows; i++)
        for (int j = 0; j < img.cols; j++) {
            Vec3b p = img.at<Vec3b>(i, j);
            data.push_back(p[0]);
            data.push_back(p[1]);
            data.push_back(p[2]);
        }

    return data;
}

Mat vectorToImage(const vector<int>& data, const Mat& ref) {
    Mat img(ref.rows, ref.cols, ref.type());

    int idx = 0;
    for (int i = 0; i < img.rows; i++)
        for (int j = 0; j < img.cols; j++) {
            img.at<Vec3b>(i, j)[0] = data[idx++];
            img.at<Vec3b>(i, j)[1] = data[idx++];
            img.at<Vec3b>(i, j)[2] = data[idx++];
        }

    return img;
}

// 🔥 WRITE
void writeBinary(string filename, Mat& img, vector<bool>& bits, map<int,int>& freq) {

    ofstream file(filename, ios::binary);

    int w = img.cols, h = img.rows, ch = img.channels();

    file.write((char*)&w, sizeof(int));
    file.write((char*)&h, sizeof(int));
    file.write((char*)&ch, sizeof(int));

    int size = freq.size();
    file.write((char*)&size, sizeof(int));

    for (auto& p : freq) {
        file.write((char*)&p.first, sizeof(int));
        file.write((char*)&p.second, sizeof(int));
    }

    int bitSize = bits.size();
    file.write((char*)&bitSize, sizeof(int));

    unsigned char byte = 0;
    int count = 0;

    for (bool b : bits) {
        byte = (byte << 1) | b;
        count++;

        if (count == 8) {
            file.write((char*)&byte, 1);
            byte = 0;
            count = 0;
        }
    }

    if (count > 0) {
        byte <<= (8 - count);
        file.write((char*)&byte, 1);
    }

    file.close();
}

// 🔥 READ
void readBinary(string filename, Mat& meta, vector<bool>& bits, map<int,int>& freq) {

    ifstream file(filename, ios::binary);

    int w,h,ch;
    file.read((char*)&w,sizeof(int));
    file.read((char*)&h,sizeof(int));
    file.read((char*)&ch,sizeof(int));

    meta = Mat(h,w,CV_8UC3);

    int size;
    file.read((char*)&size,sizeof(int));

    for(int i=0;i<size;i++){
        int k,v;
        file.read((char*)&k,sizeof(int));
        file.read((char*)&v,sizeof(int));
        freq[k]=v;
    }

    int bitSize;
    file.read((char*)&bitSize,sizeof(int));

    bits.clear();

    while(file.peek()!=EOF){
        unsigned char byte;
        file.read((char*)&byte,1);

        for(int i=7;i>=0;i--){
            if(bits.size()<bitSize)
                bits.push_back((byte>>i)&1);
        }
    }
}

// PSNR
double calculatePSNR(Mat& I1, Mat& I2) {
    Mat s1;
    absdiff(I1, I2, s1);
    s1.convertTo(s1, CV_32F);
    s1 = s1.mul(s1);

    Scalar s = sum(s1);
    double mse = (s[0]+s[1]+s[2])/(I1.total()*I1.channels());

    if (mse == 0) return INFINITY;

    return 10.0 * log10((255*255)/mse);
}