#include <opencv2/opencv.hpp>
#include <opencv2/geometry/2d.hpp>
#include <iostream>

using namespace cv;
using namespace std;


int main() {
    // ↓ 改成你自己的图片（用英文文件名，避开中文路径打不开的坑）
    Mat img = imread("D:/code/assignments/hw3/test.jpg");
    if (img.empty()) {
        cout << "读不到图片，检查路径" << endl;
        return -1;
    }
    namedWindow("Display Image", WINDOW_AUTOSIZE);
    imshow("Display Image", img);
    Mat gray;
    cvtColor(img, gray, COLOR_BGR2GRAY);
    Mat blur_img;
    GaussianBlur(gray, blur_img, Size(5, 5), 0, 0);
    imshow("Blur", blur_img);
    Mat binary_img;
    threshold(blur_img, binary_img, 180,255,THRESH_BINARY);
    Mat kernel = getStructuringElement(MORPH_RECT, Size(5, 5));
    morphologyEx(binary_img, binary_img, MORPH_OPEN, kernel);
    morphologyEx(binary_img, binary_img, MORPH_CLOSE, kernel);
    imshow("Binary", binary_img);
    vector<vector<Point> > contours;
    findContours(binary_img.clone(), contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    for (size_t i = 0; i < contours.size(); i++) {
        double area = contourArea(contours[i]);
        if (area > 1000||area<500) continue;
        drawContours(img, contours,i, Scalar(0,255,0), 2);
        imshow("Contours", img);
        waitKey(0);
        
    }
}
