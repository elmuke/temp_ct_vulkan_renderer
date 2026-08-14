//
// Created by Enrique on 03/06/2022.
//
#include <gtest/gtest.h>
#include <Interface/RenderInterface.h>
#include <File/FileReader.h>
#include <opencv2/core/mat.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <Export/RenderBuilder.h>
#include <spdlog/sinks/basic_file_sink.h>
#include "TestConst.h"

using namespace cv;
using namespace std;
using namespace scraphat::render;
using namespace scraphat;

shared_ptr<spdlog::logger> loggerFile1 = spdlog::basic_logger_mt("ibllog", "log.txt");

TEST(IBLRenderTest, renderIBLNoSkyBox)
{
    FileReader _reader("./data/IBL_Street/simulation.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./data/IBL_Street/render IBL.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile1);
    builder.overrideIBLWorkingPath("./data/IBL_Street/");
    auto _render = builder.buildRender();

    auto end = high_resolution_clock::now();
    {
        //render the window
        shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
        _rend->setBackground(1, 1, 1, 0);
        _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
        _rend->setSaveOnFile(true);
        _rend->setShowWindow(false);
        _rend->setRotationDegree(180);
        _rend->setImageDir("./images/");
        _rend->renderAllUseViewPorts(false);

        _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setTexturesForMesh(0, "./Data/IBL_Street/", "rendering.bin");
        _rend->setTexturesForMesh(1, "./Data/IBL_Street/", "rendering.bin");
        _rend->setRenderImgPrefix("IBL_Street_spheres_noSkyBox_0000");
        _rend->init();
        _rend->render();
    }

    Mat src_base, hsv_base;
    Mat src_base180, hsv_base180;

    Mat src_test, hsv_test;
    Mat src_test180, hsv_test180;

    //reading ok images
    src_base = imread("./data/IBL_Street/IBL_Street_spheres_noSkyBox_0000.jpg", 1);
    src_base180 = imread("./data/IBL_Street/IBL_Street_spheres_noSkyBox_0001.jpg", 1);

    //reading generated images
    src_test = imread("./images/IBL_Street_spheres_noSkyBox_0000.jpg", 1);
    src_test180 = imread("./images/IBL_Street_spheres_noSkyBox_0001.jpg", 1);

    /// Convert to HSV
    cvtColor(src_base, hsv_base, COLOR_BGR2HSV);
    cvtColor(src_base180, hsv_base180, COLOR_BGR2HSV);

    cvtColor(src_test, hsv_test, COLOR_BGR2HSV);
    cvtColor(src_test180, hsv_test180, COLOR_BGR2HSV);

    /// Using 50 bins for hue and 60 for saturation
    int h_bins = 50; int s_bins = 60;
    int histSize[] = { h_bins, s_bins };

    // hue varies from 0 to 179, saturation from 0 to 255
    float h_ranges[] = { 0, 256 };
    float s_ranges[] = { 0, 256 };

    const float* ranges[] = { h_ranges, s_ranges };

    // Use the o-th and 1-st channels
    int channels[] = { 0, 1, 2 };


    /// Histograms
    MatND hist_base;
    MatND hist_base180;
    MatND hist_test;
    MatND hist_test180;

    //calculate histogram of 0 degree ok image
    calcHist(&hsv_base, 1, channels, Mat(), hist_base, 2, histSize, ranges, true, false);
    normalize(hist_base, hist_base, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree ok image
    calcHist(&hsv_base180, 1, channels, Mat(), hist_base180, 2, histSize, ranges, true, false);
    normalize(hist_base180, hist_base180, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 0 degree test image
    calcHist(&hsv_test, 1, channels, Mat(), hist_test, 2, histSize, ranges, true, false);
    normalize(hist_test, hist_test, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree test image
    calcHist(&hsv_test180, 1, channels, Mat(), hist_test180, 2, histSize, ranges, true, false);
    normalize(hist_test180, hist_test180, 0, 1, NORM_MINMAX, -1, Mat());

    /// Apply the histogram comparison methods
    for (int i = 0; i < 4; i++)
    {
        int compare_method = i;
        double base_test = compareHist(hist_base, hist_test, compare_method);
        double base180_test180 = compareHist(hist_base180, hist_test180, compare_method);

        printf(" Method [%d] base_test, base180_test180: %f, %f\n", i, base_test, base180_test180);
    }

    //Correlation test(higher value, more accurate)
    int compare_method = 0;
    double base_testCorrelation = compareHist(hist_base, hist_test, compare_method);
    double base180_test180Correlation = compareHist(hist_base180, hist_test180, compare_method);
    //CV_COMP_CORREL: [-1;1] where 1 is perfect match and -1 is the worst
    //7% different
    EXPECT_NEAR(base_testCorrelation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Correlation, 1.00f, IMAGE_DIFFERENCE);

    //ChiSquare Test (lesser value, more accurate)
    //compare_method = 1;
    //double base_testChiSquare = compareHist(hist_base, hist_test, compare_method);
    //double base180_test180ChiSquare = compareHist(hist_base180, hist_test180, compare_method);
    //EXPECT_NEAR(base_testChiSquare, 0.00f, 0.1f);
    //EXPECT_NEAR(base180_test180ChiSquare, 0.00f, 0.1f);

    //Bhattacharyya test(lesser value, more accurate)
    compare_method = 3;
    double base_testBhattacharyya = compareHist(hist_base, hist_test, compare_method);
    double base180_test180Bhattacharyya = compareHist(hist_base180, hist_test180, compare_method);
    EXPECT_NEAR(base_testBhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
}

TEST(IBLRenderTest, renderIBLSkyBox)
{
    FileReader _reader("./data/IBL_Street/simulation.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./data/IBL_Street/render IBL-skybox.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile1);
    builder.overrideIBLWorkingPath("./data/IBL_Street/");
    auto _render = builder.buildRender();

    auto end = high_resolution_clock::now();
    {
        //render the window
        shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
        _rend->setBackground(1, 1, 1, 0);
        _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
        _rend->setSaveOnFile(true);
        _rend->setShowWindow(false);
        _rend->setRotationDegree(180);
        _rend->setImageDir("./images/");
        _rend->renderAllUseViewPorts(false);

        _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setTexturesForMesh(0, "./Data/IBL_Street/", "rendering.bin");
        _rend->setTexturesForMesh(1, "./Data/IBL_Street/", "rendering.bin");
        _rend->setRenderImgPrefix("IBL_Street_spheres_SkyBox_0000");
        _rend->init();
        _rend->render();
    }

    Mat src_base, hsv_base;
    Mat src_base180, hsv_base180;

    Mat src_test, hsv_test;
    Mat src_test180, hsv_test180;

    //reading ok images
    src_base = imread("./data/IBL_Street/IBL_Street_spheres_SkyBox_0000.jpg", 1);
    src_base180 = imread("./data/IBL_Street/IBL_Street_spheres_SkyBox_0001.jpg", 1);

    //reading generated images
    src_test = imread("./images/IBL_Street_spheres_SkyBox_0000.jpg", 1);
    src_test180 = imread("./images/IBL_Street_spheres_SkyBox_0001.jpg", 1);

    /// Convert to HSV
    cvtColor(src_base, hsv_base, COLOR_BGR2HSV);
    cvtColor(src_base180, hsv_base180, COLOR_BGR2HSV);

    cvtColor(src_test, hsv_test, COLOR_BGR2HSV);
    cvtColor(src_test180, hsv_test180, COLOR_BGR2HSV);

    /// Using 50 bins for hue and 60 for saturation
    int h_bins = 50; int s_bins = 60;
    int histSize[] = { h_bins, s_bins };

    // hue varies from 0 to 179, saturation from 0 to 255
    float h_ranges[] = { 0, 256 };
    float s_ranges[] = { 0, 256 };

    const float* ranges[] = { h_ranges, s_ranges };

    // Use the o-th and 1-st channels
    int channels[] = { 0, 1, 2 };


    /// Histograms
    MatND hist_base;
    MatND hist_base180;
    MatND hist_test;
    MatND hist_test180;

    //calculate histogram of 0 degree ok image
    calcHist(&hsv_base, 1, channels, Mat(), hist_base, 2, histSize, ranges, true, false);
    normalize(hist_base, hist_base, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree ok image
    calcHist(&hsv_base180, 1, channels, Mat(), hist_base180, 2, histSize, ranges, true, false);
    normalize(hist_base180, hist_base180, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 0 degree test image
    calcHist(&hsv_test, 1, channels, Mat(), hist_test, 2, histSize, ranges, true, false);
    normalize(hist_test, hist_test, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree test image
    calcHist(&hsv_test180, 1, channels, Mat(), hist_test180, 2, histSize, ranges, true, false);
    normalize(hist_test180, hist_test180, 0, 1, NORM_MINMAX, -1, Mat());

    /// Apply the histogram comparison methods
    for (int i = 0; i < 4; i++)
    {
        int compare_method = i;
        double base_test = compareHist(hist_base, hist_test, compare_method);
        double base180_test180 = compareHist(hist_base180, hist_test180, compare_method);

        printf(" Method [%d] base_test, base180_test180: %f, %f\n", i, base_test, base180_test180);
    }

    //Correlation test(higher value, more accurate)
    int compare_method = 0;
    double base_testCorrelation = compareHist(hist_base, hist_test, compare_method);
    double base180_test180Correlation = compareHist(hist_base180, hist_test180, compare_method);
    //CV_COMP_CORREL: [-1;1] where 1 is perfect match and -1 is the worst
    //7% different
    EXPECT_NEAR(base_testCorrelation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Correlation, 1.00f, IMAGE_DIFFERENCE);

    //ChiSquare Test (lesser value, more accurate)
    //compare_method = 1;
    //double base_testChiSquare = compareHist(hist_base, hist_test, compare_method);
    //double base180_test180ChiSquare = compareHist(hist_base180, hist_test180, compare_method);
    //EXPECT_NEAR(base_testChiSquare, 0.00f, 0.1f);
    //EXPECT_NEAR(base180_test180ChiSquare, 0.00f, 0.1f);

    //Bhattacharyya test(lesser value, more accurate)
    compare_method = 3;
    double base_testBhattacharyya = compareHist(hist_base, hist_test, compare_method);
    double base180_test180Bhattacharyya = compareHist(hist_base180, hist_test180, compare_method);
    EXPECT_NEAR(base_testBhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
}


TEST(IBLRenderTest, renderRestaurantIBLNoSkyBox)
{
    FileReader _reader("./data/IBL_Restaurant/simulation.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./data/IBL_Restaurant/render IBL.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile1);
    builder.overrideIBLWorkingPath("./data/IBL_Restaurant/");
    auto _render = builder.buildRender();

    auto end = high_resolution_clock::now();
    {
        //render the window
        shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
        _rend->setBackground(1, 1, 1, 0);
        _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
        _rend->setSaveOnFile(true);
        _rend->setShowWindow(false);
        _rend->setRotationDegree(180);
        _rend->setImageDir("./images/");
        _rend->renderAllUseViewPorts(false);

        _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setTexturesForMesh(0, "./Data/IBL_Restaurant/", "rendering.bin");
        _rend->setTexturesForMesh(1, "./Data/IBL_Restaurant/", "rendering.bin");
        _rend->setRenderImgPrefix("IBL_restaurant_spheres_noSkyBox_0000");
        _rend->init();
        _rend->render();
    }

    Mat src_base, hsv_base;
    Mat src_base180, hsv_base180;

    Mat src_test, hsv_test;
    Mat src_test180, hsv_test180;

    //reading ok images
    src_base = imread("./data/IBL_Restaurant/IBL_restaurant_spheres_noSkyBox_0000.jpg", 1);
    src_base180 = imread("./data/IBL_Restaurant/IBL_restaurant_spheres_noSkyBox_0001.jpg", 1);

    //reading generated images
    src_test = imread("./images/IBL_restaurant_spheres_noSkyBox_0000.jpg", 1);
    src_test180 = imread("./images/IBL_restaurant_spheres_noSkyBox_0001.jpg", 1);

    /// Convert to HSV
    cvtColor(src_base, hsv_base, COLOR_BGR2HSV);
    cvtColor(src_base180, hsv_base180, COLOR_BGR2HSV);

    cvtColor(src_test, hsv_test, COLOR_BGR2HSV);
    cvtColor(src_test180, hsv_test180, COLOR_BGR2HSV);

    /// Using 50 bins for hue and 60 for saturation
    int h_bins = 50; int s_bins = 60;
    int histSize[] = { h_bins, s_bins };

    // hue varies from 0 to 179, saturation from 0 to 255
    float h_ranges[] = { 0, 256 };
    float s_ranges[] = { 0, 256 };

    const float* ranges[] = { h_ranges, s_ranges };

    // Use the o-th and 1-st channels
    int channels[] = { 0, 1, 2 };


    /// Histograms
    MatND hist_base;
    MatND hist_base180;
    MatND hist_test;
    MatND hist_test180;

    //calculate histogram of 0 degree ok image
    calcHist(&hsv_base, 1, channels, Mat(), hist_base, 2, histSize, ranges, true, false);
    normalize(hist_base, hist_base, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree ok image
    calcHist(&hsv_base180, 1, channels, Mat(), hist_base180, 2, histSize, ranges, true, false);
    normalize(hist_base180, hist_base180, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 0 degree test image
    calcHist(&hsv_test, 1, channels, Mat(), hist_test, 2, histSize, ranges, true, false);
    normalize(hist_test, hist_test, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree test image
    calcHist(&hsv_test180, 1, channels, Mat(), hist_test180, 2, histSize, ranges, true, false);
    normalize(hist_test180, hist_test180, 0, 1, NORM_MINMAX, -1, Mat());

    /// Apply the histogram comparison methods
    for (int i = 0; i < 4; i++)
    {
        int compare_method = i;
        double base_test = compareHist(hist_base, hist_test, compare_method);
        double base180_test180 = compareHist(hist_base180, hist_test180, compare_method);

        printf(" Method [%d] base_test, base180_test180: %f, %f\n", i, base_test, base180_test180);
    }

    //Correlation test(higher value, more accurate)
    int compare_method = 0;
    double base_testCorrelation = compareHist(hist_base, hist_test, compare_method);
    double base180_test180Correlation = compareHist(hist_base180, hist_test180, compare_method);
    //CV_COMP_CORREL: [-1;1] where 1 is perfect match and -1 is the worst
    //7% different
    EXPECT_NEAR(base_testCorrelation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Correlation, 1.00f, IMAGE_DIFFERENCE);

    //ChiSquare Test (lesser value, more accurate)
    //compare_method = 1;
    //double base_testChiSquare = compareHist(hist_base, hist_test, compare_method);
    //double base180_test180ChiSquare = compareHist(hist_base180, hist_test180, compare_method);
    //EXPECT_NEAR(base_testChiSquare, 0.00f, 0.1f);
    //EXPECT_NEAR(base180_test180ChiSquare, 0.00f, 0.1f);

    //Bhattacharyya test(lesser value, more accurate)
    compare_method = 3;
    double base_testBhattacharyya = compareHist(hist_base, hist_test, compare_method);
    double base180_test180Bhattacharyya = compareHist(hist_base180, hist_test180, compare_method);
    EXPECT_NEAR(base_testBhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
}

TEST(IBLRenderTest, renderIBLRestaurantSkyBox)
{
    FileReader _reader("./data/IBL_Restaurant/simulation.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./data/IBL_Restaurant/render IBL-skybox.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile1);
    builder.overrideIBLWorkingPath("./data/IBL_Restaurant/");
    auto _render = builder.buildRender();

    auto end = high_resolution_clock::now();
    {
        //render the window
        shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
        _rend->setBackground(1, 1, 1, 0);
        _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
        _rend->setSaveOnFile(true);
        _rend->setShowWindow(false);
        _rend->setRotationDegree(180);
        _rend->setImageDir("./images/");
        _rend->renderAllUseViewPorts(false);

        _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setTexturesForMesh(0, "./Data/IBL_Restaurant/", "rendering.bin");
        _rend->setTexturesForMesh(1, "./Data/IBL_Restaurant/", "rendering.bin");
        _rend->setRenderImgPrefix("IBL_restaurant_spheres_SkyBox_0000");
        _rend->init();
        _rend->render();
    }

    Mat src_base, hsv_base;
    Mat src_base180, hsv_base180;

    Mat src_test, hsv_test;
    Mat src_test180, hsv_test180;

    //reading ok images
    src_base = imread("./data/IBL_Restaurant/IBL_restaurant_spheres_SkyBox_0000.jpg", 1);
    src_base180 = imread("./data/IBL_Restaurant/IBL_restaurant_spheres_SkyBox_0001.jpg", 1);

    //reading generated images
    src_test = imread("./images/IBL_restaurant_spheres_SkyBox_0000.jpg", 1);
    src_test180 = imread("./images/IBL_restaurant_spheres_SkyBox_0001.jpg", 1);

    /// Convert to HSV
    cvtColor(src_base, hsv_base, COLOR_BGR2HSV);
    cvtColor(src_base180, hsv_base180, COLOR_BGR2HSV);

    cvtColor(src_test, hsv_test, COLOR_BGR2HSV);
    cvtColor(src_test180, hsv_test180, COLOR_BGR2HSV);

    /// Using 50 bins for hue and 60 for saturation
    int h_bins = 50; int s_bins = 60;
    int histSize[] = { h_bins, s_bins };

    // hue varies from 0 to 179, saturation from 0 to 255
    float h_ranges[] = { 0, 256 };
    float s_ranges[] = { 0, 256 };

    const float* ranges[] = { h_ranges, s_ranges };

    // Use the o-th and 1-st channels
    int channels[] = { 0, 1, 2 };


    /// Histograms
    MatND hist_base;
    MatND hist_base180;
    MatND hist_test;
    MatND hist_test180;

    //calculate histogram of 0 degree ok image
    calcHist(&hsv_base, 1, channels, Mat(), hist_base, 2, histSize, ranges, true, false);
    normalize(hist_base, hist_base, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree ok image
    calcHist(&hsv_base180, 1, channels, Mat(), hist_base180, 2, histSize, ranges, true, false);
    normalize(hist_base180, hist_base180, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 0 degree test image
    calcHist(&hsv_test, 1, channels, Mat(), hist_test, 2, histSize, ranges, true, false);
    normalize(hist_test, hist_test, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree test image
    calcHist(&hsv_test180, 1, channels, Mat(), hist_test180, 2, histSize, ranges, true, false);
    normalize(hist_test180, hist_test180, 0, 1, NORM_MINMAX, -1, Mat());

    /// Apply the histogram comparison methods
    for (int i = 0; i < 4; i++)
    {
        int compare_method = i;
        double base_test = compareHist(hist_base, hist_test, compare_method);
        double base180_test180 = compareHist(hist_base180, hist_test180, compare_method);

        printf(" Method [%d] base_test, base180_test180: %f, %f\n", i, base_test, base180_test180);
    }

    //Correlation test(higher value, more accurate)
    int compare_method = 0;
    double base_testCorrelation = compareHist(hist_base, hist_test, compare_method);
    double base180_test180Correlation = compareHist(hist_base180, hist_test180, compare_method);
    //CV_COMP_CORREL: [-1;1] where 1 is perfect match and -1 is the worst
    //7% different
    EXPECT_NEAR(base_testCorrelation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Correlation, 1.00f, IMAGE_DIFFERENCE);

    //ChiSquare Test (lesser value, more accurate)
    //compare_method = 1;
    //double base_testChiSquare = compareHist(hist_base, hist_test, compare_method);
    //double base180_test180ChiSquare = compareHist(hist_base180, hist_test180, compare_method);
    //EXPECT_NEAR(base_testChiSquare, 0.00f, 0.1f);
    //EXPECT_NEAR(base180_test180ChiSquare, 0.00f, 0.1f);

    //Bhattacharyya test(lesser value, more accurate)
    compare_method = 3;
    double base_testBhattacharyya = compareHist(hist_base, hist_test, compare_method);
    double base180_test180Bhattacharyya = compareHist(hist_base180, hist_test180, compare_method);
    EXPECT_NEAR(base_testBhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
}




