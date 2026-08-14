//
// Created by Enrique on 24/02/2022.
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

shared_ptr<spdlog::logger> loggingFile = spdlog::basic_logger_mt("render1", "log1.txt");
RenderBuilder builder;
std::shared_ptr<IRender> _render;

TEST(MultiRenderTest, RenderFullShirtCamisaAvatar)
{
    shared_ptr<Data> data = make_shared<Data>();
    FileReader _reader("./data/avatar/shirt/mesh.gmt");
    _reader.setData(data);
    _reader.readAll();

    FileReader _reader2("./data/avatar/pants/mesh.gmt");
    _reader2.setData(data);
    _reader2.readAll();

    FileReader _reader1("./data/avatar/avatar.gmt");
    _reader1.setData(data);
    _reader1.readAll();

    int amount;
    ifstream file("./data/avatar/shirt/tensions.txt");

    file >> amount;
    _reader.getData()->getMeshManager()->getMesh(0)->getMesh()->setTensionValuesQtty(amount);
    float tens;
    for (int i = 0; i < amount; i++)
    {
        file >> tens;
        data->getMeshManager()->getMesh(0)->getMesh()->addTensionValue(tens);
    }

    ifstream file1("./data/avatar/pants/tensions.txt");

    file1 >> amount;
    _reader.getData()->getMeshManager()->getMesh(1)->getMesh()->setTensionValuesQtty(amount);
    for (int i = 0; i < amount; i++)
    {
        file1 >> tens;
        data->getMeshManager()->getMesh(1)->getMesh()->addTensionValue(tens);
    }

    data->getMeshManager()->getMesh(0)->getElements()->at(0)->setTextureId(1);
    data->getMeshManager()->getMesh(1)->getElements()->at(0)->setTextureId(1);
    data->getMeshManager()->getMesh(2)->getElements()->at(0)->setTextureId(1);


#ifdef LOG
    auto end = high_resolution_clock::now();
#endif
    builder.setIniFile("render.ini");
    builder.setWorkingPath(".");


    shared_ptr<vector<string>> text = make_shared<vector<string>>();
    text->push_back(".\\data\\avatar\\shirt\\rendering.bin");
    text->push_back(".\\data\\avatar\\pants\\rendering.bin");
    text->push_back(".\\data\\avatar\\Mulato.avatar_shader");
    builder.setTextures(text);
    builder.setRotationDegree(90);
    builder.setLogger(loggingFile);
    _render = builder.buildRender();

    auto start = high_resolution_clock::now();
    shared_ptr<RenderInterface> rend = std::dynamic_pointer_cast<RenderInterface>(_render);
    rend->setShowWindow(false);
    rend->setSaveOnFile(true);
    rend->setExportToMemory(true);
    rend->setImageDir("./images/");
    rend->setRenderImgPrefix("shortPantAvatarMulti_0000");

    _render->setMesh(_reader.getData()->getMeshManager()->getMeshes());
    _render->setTexturesForMesh(0, "./data/avatar/shirt/", "rendering.bin");
    _render->setTexturesForMesh(1, "./data/avatar/pants/", "rendering.bin");
    _render->setTexturesForMesh(2, "./data/avatar/", "Mulato.avatar_shader");

    _render->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _render->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
    _render->setRenderModelForMesh(1, RENDER_MODEL_TYPE::RENDER_PBR);
    _render->setRenderModelForMesh(2, RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
    _render->init();
    _render->render();

    Mat src_base, hsv_base;
    Mat src_base90, hsv_base90;
    Mat src_base180, hsv_base180;
    Mat src_base270, hsv_base270;

    Mat src_test, hsv_test;
    Mat src_test90, hsv_test90;
    Mat src_test180, hsv_test180;
    Mat src_test270, hsv_test270;

    //reading ok images
    src_base = imread("./data/avatar/shortPantAvatar_0000.jpg", 1);
    src_base90 = imread("./data/avatar/shortPantAvatar_0001.jpg", 1);
    src_base180 = imread("./data/avatar/shortPantAvatar_0002.jpg", 1);
    src_base270 = imread("./data/avatar/shortPantAvatar_0003.jpg", 1);

    //reading generated images
    src_test = imread("./images/shortPantAvatarMulti_0000.jpg", 1);
    src_test90 = imread("./images/shortPantAvatarMulti_0001.jpg", 1);
    src_test180 = imread("./images/shortPantAvatarMulti_0002.jpg", 1);
    src_test270 = imread("./images/shortPantAvatarMulti_0003.jpg", 1);

    /// Convert to HSV
    cvtColor(src_base, hsv_base, COLOR_BGR2HSV);
    cvtColor(src_base90, hsv_base90, COLOR_BGR2HSV);
    cvtColor(src_base180, hsv_base180, COLOR_BGR2HSV);
    cvtColor(src_base270, hsv_base270, COLOR_BGR2HSV);

    cvtColor(src_test, hsv_test, COLOR_BGR2HSV);
    cvtColor(src_test90, hsv_test90, COLOR_BGR2HSV);
    cvtColor(src_test180, hsv_test180, COLOR_BGR2HSV);
    cvtColor(src_test270, hsv_test270, COLOR_BGR2HSV);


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
    MatND hist_base90;
    MatND hist_base180;
    MatND hist_base270;

    MatND hist_test;
    MatND hist_test90;
    MatND hist_test180;
    MatND hist_test270;

    //calculate histogram of 0 degree ok image
    calcHist(&hsv_base, 1, channels, Mat(), hist_base, 2, histSize, ranges, true, false);
    normalize(hist_base, hist_base, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 90 degree ok image
    calcHist(&hsv_base90, 1, channels, Mat(), hist_base90, 2, histSize, ranges, true, false);
    normalize(hist_base90, hist_base90, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree ok image
    calcHist(&hsv_base180, 1, channels, Mat(), hist_base180, 2, histSize, ranges, true, false);
    normalize(hist_base180, hist_base180, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree ok image
    calcHist(&hsv_base270, 1, channels, Mat(), hist_base270, 2, histSize, ranges, true, false);
    normalize(hist_base270, hist_base270, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 0 degree test image
    calcHist(&hsv_test, 1, channels, Mat(), hist_test, 2, histSize, ranges, true, false);
    normalize(hist_test, hist_test, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 0 degree test image
    calcHist(&hsv_test90, 1, channels, Mat(), hist_test90, 2, histSize, ranges, true, false);
    normalize(hist_test90, hist_test90, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree test image
    calcHist(&hsv_test180, 1, channels, Mat(), hist_test180, 2, histSize, ranges, true, false);
    normalize(hist_test180, hist_test180, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree test image
    calcHist(&hsv_test270, 1, channels, Mat(), hist_test270, 2, histSize, ranges, true, false);
    normalize(hist_test270, hist_test270, 0, 1, NORM_MINMAX, -1, Mat());


    /// Apply the histogram comparison methods
    for (int i = 0; i < 4; i++)
    {
        int compare_method = i;
        double base_test = compareHist(hist_base, hist_test, compare_method);
        double base90_test90 = compareHist(hist_base, hist_test, compare_method);
        double base180_test180 = compareHist(hist_base180, hist_test180, compare_method);
        double base270_test270 = compareHist(hist_base180, hist_test180, compare_method);

        printf(" Method [%d] base_test, base_test90, base180_test180, base_test270: %f, %f, %f, %f\n", i, base_test, base90_test90, base180_test180, base270_test270);
    }

    //Correlation test(higher value, more accurate)
    int compare_method = 0;
    double base_testCorrelation = compareHist(hist_base, hist_test, compare_method);
    double base90_test90Correlation = compareHist(hist_base90, hist_test90, compare_method);
    double base180_test180Correlation = compareHist(hist_base180, hist_test180, compare_method);
    double base270_test270Correlation = compareHist(hist_base270, hist_test270, compare_method);

    //CV_COMP_CORREL: [-1;1] where 1 is perfect match and -1 is the worst
    //7% different
    EXPECT_NEAR(base_testCorrelation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base90_test90Correlation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Correlation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base270_test270Correlation, 1.00f, IMAGE_DIFFERENCE);

    //ChiSquare Test (lesser value, more accurate)
    //compare_method = 1;
    //double base_testChiSquare = compareHist(hist_base, hist_test, compare_method);
    //double base180_test180ChiSquare = compareHist(hist_base180, hist_test180, compare_method);
    //EXPECT_NEAR(base_testChiSquare, 0.00f, 0.1f);
    //EXPECT_NEAR(base180_test180ChiSquare, 0.00f, 0.1f);

    //Bhattacharyya test(lesser value, more accurate)
    compare_method = 3;
    double base_testBhattacharyya = compareHist(hist_base, hist_test, compare_method);
    double base90_test90Bhattacharyya = compareHist(hist_base90, hist_test90, compare_method);
    double base180_test180Bhattacharyya = compareHist(hist_base180, hist_test180, compare_method);
    double base270_test270Bhattacharyya = compareHist(hist_base270, hist_test270, compare_method);

    EXPECT_NEAR(base_testBhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base90_test90Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base270_test270Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
}


TEST(MultiRenderTest, renderAvatarMulatoOnly)
{
    shared_ptr<Data> data = make_shared<Data>();

    FileReader _reader1("./data/avatar/avatar.gmt");
    _reader1.setData(data);
    _reader1.readAll();

    data->getMeshManager()->getMesh(0)->getElements()->at(0)->setTextureId(1);

#ifdef LOG
    auto end = high_resolution_clock::now();
#endif
    //render the window
    //RenderInterface _rend(manager.getDXResource(id)->getResource());

    _render->restart();

    shared_ptr<RenderInterface> rend = std::dynamic_pointer_cast<RenderInterface>(_render);
    rend->setShowWindow(false);
    rend->setSaveOnFile(true);
    rend->setImageDir("./images/");
    rend->setRenderImgPrefix("avatarMulatoOnlyMixed_0000");
    rend->setRotationDegree(90);

    _render->setMesh(_reader1.getData()->getMeshManager()->getMeshes());
    _render->setTexturesForMesh(0, "./data/avatar/", "Mulato.avatar_shader");
//    _render->set
    _render->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _render->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
    _render->init();
    _render->render();

    Mat src_base, hsv_base;
    Mat src_base90, hsv_base90;
    Mat src_base180, hsv_base180;
    Mat src_base270, hsv_base270;

    Mat src_test, hsv_test;
    Mat src_test90, hsv_test90;
    Mat src_test180, hsv_test180;
    Mat src_test270, hsv_test270;

    //reading ok images
    src_base = imread("./data/avatar/avatarMixed_0000.jpg", 1);
    src_base90 = imread("./data/avatar/avatarMixed_0001.jpg", 1);
    src_base180 = imread("./data/avatar/avatarMixed_0002.jpg", 1);
    src_base270 = imread("./data/avatar/avatarMixed_0003.jpg", 1);

    //reading generated images
    src_test = imread("./images/avatarMulatoOnlyMixed_0000.jpg", 1);
    src_test90 = imread("./images/avatarMulatoOnlyMixed_0001.jpg", 1);
    src_test180 = imread("./images/avatarMulatoOnlyMixed_0002.jpg", 1);
    src_test270 = imread("./images/avatarMulatoOnlyMixed_0003.jpg", 1);

    /// Convert to HSV
    cvtColor(src_base, hsv_base, COLOR_BGR2HSV);
    cvtColor(src_base90, hsv_base90, COLOR_BGR2HSV);
    cvtColor(src_base180, hsv_base180, COLOR_BGR2HSV);
    cvtColor(src_base270, hsv_base270, COLOR_BGR2HSV);

    cvtColor(src_test, hsv_test, COLOR_BGR2HSV);
    cvtColor(src_test90, hsv_test90, COLOR_BGR2HSV);
    cvtColor(src_test180, hsv_test180, COLOR_BGR2HSV);
    cvtColor(src_test270, hsv_test270, COLOR_BGR2HSV);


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
    MatND hist_base90;
    MatND hist_base180;
    MatND hist_base270;

    MatND hist_test;
    MatND hist_test90;
    MatND hist_test180;
    MatND hist_test270;

    //calculate histogram of 0 degree ok image
    calcHist(&hsv_base, 1, channels, Mat(), hist_base, 2, histSize, ranges, true, false);
    normalize(hist_base, hist_base, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 90 degree ok image
    calcHist(&hsv_base90, 1, channels, Mat(), hist_base90, 2, histSize, ranges, true, false);
    normalize(hist_base90, hist_base90, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree ok image
    calcHist(&hsv_base180, 1, channels, Mat(), hist_base180, 2, histSize, ranges, true, false);
    normalize(hist_base180, hist_base180, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree ok image
    calcHist(&hsv_base270, 1, channels, Mat(), hist_base270, 2, histSize, ranges, true, false);
    normalize(hist_base270, hist_base270, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 0 degree test image
    calcHist(&hsv_test, 1, channels, Mat(), hist_test, 2, histSize, ranges, true, false);
    normalize(hist_test, hist_test, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 0 degree test image
    calcHist(&hsv_test90, 1, channels, Mat(), hist_test90, 2, histSize, ranges, true, false);
    normalize(hist_test90, hist_test90, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree test image
    calcHist(&hsv_test180, 1, channels, Mat(), hist_test180, 2, histSize, ranges, true, false);
    normalize(hist_test180, hist_test180, 0, 1, NORM_MINMAX, -1, Mat());

    //calculate histogram of 180 degree test image
    calcHist(&hsv_test270, 1, channels, Mat(), hist_test270, 2, histSize, ranges, true, false);
    normalize(hist_test270, hist_test270, 0, 1, NORM_MINMAX, -1, Mat());


    /// Apply the histogram comparison methods
    for (int i = 0; i < 4; i++)
    {
        int compare_method = i;
        double base_test = compareHist(hist_base, hist_test, compare_method);
        double base90_test90 = compareHist(hist_base, hist_test, compare_method);
        double base180_test180 = compareHist(hist_base180, hist_test180, compare_method);
        double base270_test270 = compareHist(hist_base180, hist_test180, compare_method);

        printf(" Method [%d] base_test, base_test90, base180_test180, base_test270: %f, %f, %f, %f\n", i, base_test, base90_test90, base180_test180, base270_test270);
    }

    //Correlation test(higher value, more accurate)
    int compare_method = 0;
    double base_testCorrelation = compareHist(hist_base, hist_test, compare_method);
    double base90_test90Correlation = compareHist(hist_base90, hist_test90, compare_method);
    double base180_test180Correlation = compareHist(hist_base180, hist_test180, compare_method);
    double base270_test270Correlation = compareHist(hist_base270, hist_test270, compare_method);

    //CV_COMP_CORREL: [-1;1] where 1 is perfect match and -1 is the worst
    //7% different
    EXPECT_NEAR(base_testCorrelation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base90_test90Correlation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Correlation, 1.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base270_test270Correlation, 1.00f, IMAGE_DIFFERENCE);

    //ChiSquare Test (lesser value, more accurate)
    //compare_method = 1;
    //double base_testChiSquare = compareHist(hist_base, hist_test, compare_method);
    //double base180_test180ChiSquare = compareHist(hist_base180, hist_test180, compare_method);
    //EXPECT_NEAR(base_testChiSquare, 0.00f, 0.1f);
    //EXPECT_NEAR(base180_test180ChiSquare, 0.00f, 0.1f);

    //Bhattacharyya test(lesser value, more accurate)
    compare_method = 3;
    double base_testBhattacharyya = compareHist(hist_base, hist_test, compare_method);
    double base90_test90Bhattacharyya = compareHist(hist_base90, hist_test90, compare_method);
    double base180_test180Bhattacharyya = compareHist(hist_base180, hist_test180, compare_method);
    double base270_test270Bhattacharyya = compareHist(hist_base270, hist_test270, compare_method);

    EXPECT_NEAR(base_testBhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base90_test90Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base270_test270Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    //DestroyWindow(_rend->getWindow().getHWND());
}

TEST(MultiRenderTest, renderPBRAndInterpolation)
{
    FileReader _reader("./data/tensionserror/garment.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    int amount;
    ifstream file("./data/tensionserror/tensions.txt");

    file >> amount;
    shared_ptr<vector<float>> tension = make_shared< vector<float>>();
    tension->reserve(amount);
    float tens;
    for (int i = 0; i < amount; i++)
    {
        file >> tens;
        tension->push_back(tens);
    }

    _reader.getData()->getMeshManager()->getMesh(0)->getMesh()->setTensionValues(tension);
    data->getMeshManager()->getMesh(0)->getElements()->at(0)->setTextureId(1);

    auto end = high_resolution_clock::now();
    auto start = end;
    auto tmp = end;
    {

//        _render->restart();
        //render the window
        shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
//        _rend->restart();
        _rend->setIniFile("./data/tensionserror/render.ini");
        _rend->setWorkingPath(".");
        _rend->setBackground(1, 1, 1, 0);
        _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
        _rend->setSaveOnFile(true);
        _rend->setShowWindow(false);
        _rend->setRotationDegree(180);
        _rend->setImageDir("./images/");
        _rend->renderAllUseViewPorts(false);

        _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setTexturesForMesh(0, "./data/tensionserror/", "rendering.bin");
        _rend->setRenderImgPrefix("tensionserrorMulti_pbr_0000");
        _rend->init();
        _rend->render();

        _rend->setRendererType(RENDERER_TYPE::RENDERER_COLOR_INTERPOLATION);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
        _rend->setTexturesForMesh(0, "./data/tensionserror/", "rendering.bin");
        _rend->setRenderImgPrefix("tensionserrorMulti_interpol_0000");
        _rend->render();
    }
    Mat src_base, hsv_base;
    Mat src_base180, hsv_base180;

    Mat src_test, hsv_test;
    Mat src_test180, hsv_test180;

    //reading ok images
    src_base = imread("./data/tensionsError/interpol_00.jpg", 1);
    src_base180 = imread("./data/tensionserror/interpol_01.jpg", 1);

    //reading generated images
    src_test = imread("./images/tensionserrorMulti_interpol_0000.jpg", 1);
    src_test180 = imread("./images/tensionserrorMulti_interpol_0001.jpg", 1);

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

    //reading ok images
    src_base = imread("./data/tensionserror/pbr_00.jpg", 1);
    src_base180 = imread("./data/tensionserror/pbr_01.jpg", 1);

    //reading generated images
    src_test = imread("./images/tensionserrorMulti_pbr_0000.jpg", 1);
    src_test180 = imread("./images/tensionserrorMulti_pbr_0001.jpg", 1);

    /// Convert to HSV
    cvtColor(src_base, hsv_base, COLOR_BGR2HSV);
    cvtColor(src_base180, hsv_base180, COLOR_BGR2HSV);

    cvtColor(src_test, hsv_test, COLOR_BGR2HSV);
    cvtColor(src_test180, hsv_test180, COLOR_BGR2HSV);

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
    compare_method = 0;
    base_testCorrelation = compareHist(hist_base, hist_test, compare_method);
    base180_test180Correlation = compareHist(hist_base180, hist_test180, compare_method);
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
    base_testBhattacharyya = compareHist(hist_base, hist_test, compare_method);
    base180_test180Bhattacharyya = compareHist(hist_base180, hist_test180, compare_method);
    EXPECT_NEAR(base_testBhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    EXPECT_NEAR(base180_test180Bhattacharyya, 0.00f, IMAGE_DIFFERENCE);
    //DestroyWindow(_rend->getWindow().getHWND());
}


