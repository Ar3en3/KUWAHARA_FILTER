#include <iostream>
#include "opencv2/opencv.hpp"
using namespace std;
using namespace cv;

double rectsum(Mat sat, int x1, int y1, int x2, int y2)
{
    return sat.at<double>(y2+1,x2+1)
         - sat.at<double>(y1,x2+1)
         - sat.at<double>(y2+1,x1)
         + sat.at<double>(y1,x1);
}
int main(int argc, char** argv)
{
    if (argc != 4) {
        cout << "needs 3 arguments, e.g. input.jpg output.jpg 7" << endl;
        return 0;
    }
    Mat image, image64, imagesq64;
    Mat sat, satsq, image2;

    int ksize = 0;
    try {
        ksize = stoi(argv[3]);
    }
    catch (...) {
        cout << "kernel size must be an odd integer" << endl;
        return 0;
    }
    if (ksize < 3 || ksize > 15 || ksize % 2 == 0) {
        cout << "kernel size must be odd and between 3 and 15" << endl;
        return 0;
    }
    image = imread(argv[1], IMREAD_GRAYSCALE);
    if (image.empty()) {
        cout << "could not open input image" << endl;
        return 0;
    }
    image.convertTo(image64, CV_64F);
    multiply(image64, image64, imagesq64);
    integral(image64, sat, CV_64F);
    integral(imagesq64, satsq, CV_64F);

    image2.create(image.size(), CV_8UC1);
    int radius = ksize / 2;
    int n = (radius + 1) * (radius + 1);

    for (int y = 0; y < image.rows; y++) {
        for (int x = 0; x < image.cols; x++) {

            double bestvar = numeric_limits<double>::max();
            double bestmean = image.at<uchar>(y,x);

            int xleft = max(0, x - radius);
            int xright = min(image.cols - 1, x + radius);
            int ytop = max(0, y - radius);
            int ybottom = min(image.rows - 1, y + radius);
            int rx1[4] = {xleft, x, xleft, x};
            int ry1[4] = {ytop, ytop, y, y};
            int rx2[4] = {x, xright, x, xright};
            int ry2[4] = {y, y, ybottom, ybottom};

            for (int i = 0; i < 4; i++) {
                int x1 = rx1[i];
                int y1 = ry1[i];
                int x2 = rx2[i];
                int y2 = ry2[i];

                if (x1 > x2 || y1 > y2) continue;

                double sum = rectsum(sat, x1, y1, x2, y2);
                double sqsum = rectsum(satsq, x1, y1, x2, y2);
                double mean = sum / (double)n;
                double var = sqsum - (sum * sum) / (double)n;

                if (var < bestvar) {
                    bestvar = var;
                    bestmean = mean;
                }
            }
            image2.at<uchar>(y,x) = saturate_cast<uchar>(bestmean + 0.5);
        }
    }
    if (!imwrite(argv[2], image2)) {
        cout << "could not save output image" << endl;
        return 0;
    }
    return 0;
}