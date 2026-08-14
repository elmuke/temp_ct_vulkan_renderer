#define VMA_IMPLEMENTATION
#define VMA_VULKAN_VERSION 1001000
#include <Interface/RenderInterface.h>
#include <iostream>
#include "../SHGMTFileReader/File/FileReader.h"
#include <Export/RenderBuilder.h>
#include <chrono>
#include <spdlog/sinks/basic_file_sink.h>

using namespace std::chrono;
using namespace std;
using namespace scraphat;
using namespace spdlog;
using namespace vk;
shared_ptr<spdlog::logger> loggerFile = spdlog::basic_logger_mt("render", "log.txt");

int renderOverall()
{
    //reading the mesh
    FileReader _reader("./data/overall/modelo.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("render.ini");
    auto _render = builder.buildRender();
    _render->setMesh(_reader.getData()->getMeshManager()->getMeshes());

    //render the window
    shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
    _rend->restart();
    _rend->setBackground(1, 1, 1, 0);
    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
    _rend->setSaveOnFile(true);
    _rend->setShowWindow(false);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
    _rend->setTexturesForMesh(0, "./data/overall/", "modelo.shd");
    _rend->setRotationDegree(180);
    _rend->setImageDir("./images/");
    _rend->setRenderImgPrefix("overall_0000");
    _rend->init();
    _rend->render();

    return 0;
}

int renderMinifalda()
{

    int size = sizeof(Vertex);


    FileReader _reader("./Data/minifalda/minifalda.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("render.ini");
    builder.setLogger(loggerFile);
    auto rend = builder.buildRender();
    rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());

    shared_ptr<scraphat::RenderInterface> _rend = std::dynamic_pointer_cast<scraphat::RenderInterface>(rend);
    _rend->setShowWindow(false);
    _rend->setSaveOnFile(true);
    _rend->setImageDir("./images/");
    _rend->setRenderImgPrefix("pbr_0000");

    _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
    _rend->setTexturesForMesh(0, "./Data/minifalda/minifalda.shader/", "minifalda.shd");
    _rend->init();
    _rend->render();


    //render the window
/*	scraphat::RenderInterface _rend;
	//_rend.setupViewPort(2048, 2048);
	_rend.setWorkingPath(".");
	_rend.setBackground(1, 1, 1, 0);
	_rend.setIniFile("render.ini");
	_rend.setMesh(_reader.getData()->getMeshManager()->getMeshes());
	_rend.setSaveOnFile(true);
	_rend.setShowWindow(false);
	_rend.setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
	_rend.setTexturesForMesh(0, "../Data/minifalda/minifalda.shader/", "minifalda.shd");
	_rend.setRotationDegree(180);
	_rend.setImageDir("../images/");
	_rend.init();

	return _rend.render();*/
    return 0;
}

int renderTestTensionsError()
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

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setLogger(loggerFile);
    shared_ptr<vector<string>> text = make_shared<vector<string>>();
    text->push_back(".\\data\\tensionserror\\rendering.bin");
    builder.setRotationDegree(90);
    builder.setIniFile("./render.ini");
    auto _rend = builder.buildRender();

    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());

    shared_ptr<RenderInterface> rend = std::dynamic_pointer_cast<RenderInterface>(_rend);
    rend->setShowWindow(true);
    rend->setSaveOnFile(false);
    rend->setExportToMemory(true);

    rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
    rend->setTexturesForMesh(0, "./data/tensionserror/", "rendering.bin");
    rend->setRenderImgPrefix("prefix_0000");
    rend->init();
    rend->render();

    rend->setRendererType(RENDERER_TYPE::RENDERER_COLOR_INTERPOLATION);
    rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
    rend->setTexturesForMesh(0, "./data/tensionserror/", "rendering.bin");
    rend->setRenderImgPrefix("0000");
//    rend->init();
    rend->render();

    return 0;
}


int renderFullShirtPants1()
{
    shared_ptr<Data> data = make_shared<Data>();
    FileReader _reader("./data/debug/shirt/mesh.gmt");
    _reader.setData(data);
    _reader.readAll();

    FileReader _reader2("./data/debug/pants/mesh.gmt");
    _reader2.setData(data);
    _reader2.readAll();

    FileReader _reader1("./data/debug/avatar.gmt");
    _reader1.setData(data);
    _reader1.readAll();

    int amount;
    ifstream file("./data/debug/shirt/tensions.txt");

    file >> amount;
    _reader.getData()->getMeshManager()->getMesh(0)->getMesh()->setTensionValuesQtty(amount);
    float tens;
    for (int i = 0; i < amount; i++)
    {
        file >> tens;
        data->getMeshManager()->getMesh(0)->getMesh()->addTensionValue(tens);
    }

    ifstream file1("./data/debug/pants/tensions.txt");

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
    RenderBuilder builder;
    builder.setIniFile("render.ini");
    builder.setWorkingPath(".");
    builder.setRotationDegree(90);
    builder.setLogger(loggerFile);

    shared_ptr<vector<string>> text = make_shared<vector<string>>();
    text->push_back(".\\data\\debug\\shirt\\rendering.bin");
    text->push_back(".\\data\\debug\\pants\\rendering.bin");
    text->push_back(".\\data\\debug\\Mulato.avatar_shader");
    builder.setTextures(text);
    auto _rend = builder.buildRender();

#ifdef LOG
    auto now = high_resolution_clock::now();
    char str[256];
    sprintf(str, " Build Render TIME: %lld ms\\n", duration_cast<milliseconds>(now - end).count());
    loggerFile->info(str);
    end = high_resolution_clock::now();
#endif

    shared_ptr<RenderInterface> rend = std::dynamic_pointer_cast<RenderInterface>(_rend);
    rend->setShowWindow(true);
    rend->setSaveOnFile(true);
    rend->setExportToMemory(true);
    rend->setImageDir("./images/");
    rend->setRenderImgPrefix("pbr_0000");

    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
    _rend->setTexturesForMesh(0, "./data/debug/shirt/", "rendering.bin");
    _rend->setTexturesForMesh(1, "./data/debug/pants/", "rendering.bin");
    _rend->setTexturesForMesh(2, "./data/debug/", "Mulato.avatar_shader");

    _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
    _rend->setRenderModelForMesh(1, RENDER_MODEL_TYPE::RENDER_PBR);
    _rend->setRenderModelForMesh(2, RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
    _rend->init();
//    auto now = high_resolution_clock::now();
//    cout << " Render init time" << duration_cast<milliseconds>(now - start).count() << endl;
//    start = now;

    _rend->render();

    auto images = _rend->getRenderedImages();
    rend->setRenderImgPrefix("interpol_0000");
    _rend->setRendererType(RENDERER_TYPE::RENDERER_COLOR_INTERPOLATION);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
    _rend->setRenderModelForMesh(1, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
    _rend->setRenderModelForMesh(2, RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
    _rend->render();

//    now = high_resolution_clock::now();
//    cout << "total time " << duration_cast<milliseconds>(now - start).count() << endl;
#ifdef LOG
    now = high_resolution_clock::now();
    str[256];
    sprintf(str, " Total TIME: %lld ms\\n", duration_cast<milliseconds>(now - end).count());
    loggerFile->info(str);
#endif // LOG*/
    return 0;
}


int renderAvatarMulato()
{
    shared_ptr<Data> data = make_shared<Data>();

    FileReader _reader1("./data/debug/avatar.gmt");
    _reader1.setData(data);
    _reader1.readAll();

    data->getMeshManager()->getMesh(0)->getElements()->at(0)->setTextureId(1);


#ifdef LOG
    auto end = high_resolution_clock::now();
#endif
    RenderBuilder builder;
    builder.setIniFile("render.ini");
    builder.setWorkingPath(".");
    builder.setLogger(loggerFile);

    builder.setRotationDegree(90);
    auto _rend = builder.buildRender();

    //render the window
    //RenderInterface _rend(manager.getDXResource(id)->getResource());

    shared_ptr<RenderInterface> rend = std::dynamic_pointer_cast<RenderInterface>(_rend);
    rend->setShowWindow(true);
    rend->setSaveOnFile(true);
    rend->setImageDir("./images/");
    rend->setRenderImgPrefix("pbr_0000");


    _rend->setMesh(_reader1.getData()->getMeshManager()->getMeshes());
    _rend->setTexturesForMesh(0, "./data/debug/", "Mulato.avatar_shader");

    _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
    _rend->init();
    _rend->render();

    auto images = _rend->getRenderedImages();
    return 0;
}


int renderMuke2()
{
    shared_ptr<Data> data = make_shared<Data>();
    /*FileReader _reader1("../data/full/avatar_1.gmt");
    _reader1.setData(data);
    _reader1.readAll();*/

    FileReader _reader("./data/Muke/pantalon/simulation.bin");
    _reader.setData(data);
    _reader.readAll();

    FileReader _reader2("./data/Muke/blusa/simulation.bin");
    _reader2.setData(data);
    _reader2.readAll();

    int size = _reader.getData()->getMeshManager()->getMesh(1)->getMesh()->getMeshCoords()->size();
    _reader.getData()->getMeshManager()->getMesh(1)->getMesh()->setTensionValuesQtty(size);

    for (int i = 0; i < size/2; i++)
    {
        data->getMeshManager()->getMesh(1)->getMesh()->addTensionValue(2);
    }

    for (int i = size / 2; i < size; i++)
    {
        data->getMeshManager()->getMesh(1)->getMesh()->addTensionValue(1);
    }

    size = _reader.getData()->getMeshManager()->getMesh(0)->getMesh()->getMeshCoords()->size();
    _reader.getData()->getMeshManager()->getMesh(0)->getMesh()->setTensionValuesQtty(size);

    for (int i = 0; i < size; i++)
        data->getMeshManager()->getMesh(0)->getMesh()->addTensionValue(3);

    data->getMeshManager()->getMesh(0)->getElements()->at(0)->setTextureId(1);
    data->getMeshManager()->getMesh(1)->getElements()->at(0)->setTextureId(1);

#ifdef LOG
    auto end = high_resolution_clock::now();
#endif

    RenderBuilder builder;
    builder.setIniFile(".\\data\\Muke\\render.ini");
    builder.setWorkingPath(".");
    builder.setLogger(loggerFile);

    shared_ptr<vector<string>> text = make_shared<vector<string>>();
    text->push_back(".\\data\\Muke\\blusa\\rendering.bin");
    text->push_back(".\\data\\Muke\\pantalon\\rendering.bin");
    builder.setTextures(text);
    builder.setRotationDegree(90);
    builder.setLogger(loggerFile);
    auto _rend = builder.buildRender();

#ifdef LOG
    auto now = high_resolution_clock::now();
    char str[256];
    sprintf(str, " Build Render TIME: %lld ms\\n", duration_cast<milliseconds>(now - end).count());
    loggerFile->info(str);
    end = high_resolution_clock::now();
#endif

    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());

    _rend->setTexturesForMesh(1, "./data/muke/blusa/", "rendering.bin");
    _rend->setTexturesForMesh(0, "./data/muke/pantalon/", "rendering.bin");

    _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _rend->setRenderModelForMesh(1, RENDER_MODEL_TYPE::RENDER_PBR);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);

    shared_ptr<RenderInterface> rend = std::dynamic_pointer_cast<RenderInterface>(_rend);
    rend->setSaveOnFile(true);
    rend->setShowWindow(true);
    rend->setExportToMemory(true);

    _rend->init();
    _rend->render();

    _rend->setRendererType(RENDERER_TYPE::RENDERER_COLOR_INTERPOLATION);
    _rend->setRenderModelForMesh(1, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);

    _rend->render();
    auto images = _rend->getRenderedImages();

#ifdef LOG
    now = high_resolution_clock::now();
    str[256];
    sprintf(str, " Total TIME: %lld ms\\n", duration_cast<milliseconds>(now - end).count());
    loggerFile->info(str);
#endif // LOG*/

    return 0;
}

int renderMinifalda2()
{
    //reading the mesh
    FileReader _reader("./data/minifalda2/minifalda.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();
#ifdef LOG
    auto end = high_resolution_clock::now();
#endif
    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("render.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile);
    auto _render = builder.buildRender();
#ifdef LOG
    auto now = high_resolution_clock::now();
    char str[256];
    sprintf(str, " Build Render TIME: %lld ms\\n", duration_cast<milliseconds>(now - end).count());
    loggerFile->info(str);
    end = high_resolution_clock::now();
#endif
    //render the window
    shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
//    _rend->restart();
    _rend->setBackground(1, 1, 1, 0);
    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
    _rend->setIniFile("render.ini");
    _rend->setWorkingPath(".");
    _rend->setRotationDegree(180);
    _rend->setSaveOnFile(false);
    _rend->setShowWindow(false);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
    _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _rend->setTexturesForMesh(0,"./data/minifalda2/minifalda.shader/", "minifalda.shd");
    _rend->setRotationDegree(180);
    _rend->setRenderImgPrefix("minifalda2_0000");
    _rend->setImageDir("./images/");
    _rend->init();
    _rend->render();
    return 0;
}

int renderOverol()
{
    //reading the mesh
    FileReader _reader("./data/overol/overol.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();
#ifdef LOG
    auto end = high_resolution_clock::now();
#endif
    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./render.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile);
    cout << "BEFORE RenderBuilder::buildRender()" << endl;
    auto _render = builder.buildRender();
    cout << "AFTER RenderBuilder::buildRender()" << endl;
#ifdef LOG
    auto now = high_resolution_clock::now();
    char str[256];
    sprintf(str, " Build Render TIME: %lld ms\\n", duration_cast<milliseconds>(now - end).count());
    loggerFile->info(str);
    end = high_resolution_clock::now();
#endif
    //render the window
    shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
//    _rend->restart();
    _rend->setWorkingPath(".");
    _rend->setRotationDegree(180);
    _rend->setIniFile("./render.ini");
    _rend->setBackground(1, 1, 1, 0);
    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
    _rend->setSaveOnFile(false);
    _rend->setShowWindow(false);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
    _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _rend->setTexturesForMesh(0, "./data/overol/overol.shader/", "overol.shd");
    _rend->setRotationDegree(180);
    _rend->setImageDir("./images/");
    _rend->setRenderImgPrefix("overol_0000");
    cout << "Before RenderInterface::INIT" << endl;
    _rend->init();
    cout << "After RenderInterface::INIT" << endl;
    _rend->render();
    cout << "AFTER RenderInterface::RENDER" << endl;
#ifdef LOG
    now = high_resolution_clock::now();
    str[256];
    sprintf(str, " Total TIME: %lld ms\\n", duration_cast<milliseconds>(now - end).count());
    loggerFile->info(str);
#endif // LOG*/
    return 0;
}

int renderCamisaAOV2()
{
    //reading the mesh
    FileReader _reader("./data/camisaV2/garment.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./data/render.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile);
    auto _render = builder.buildRender();

    //render the window
    shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
//    _rend->restart();
    _rend->setWorkingPath(".");
    _rend->setRotationDegree(180);
    _rend->setIniFile("./data/render.ini");
    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
    _rend->setSaveOnFile(false);
    _rend->setShowWindow(true);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
    _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _rend->setTexturesForMesh(0, "./data/camisaV2/", "rendering.bin");
    _rend->setRotationDegree(180);
    _rend->setImageDir("./images/");
    _rend->setRenderImgPrefix("camisaV2_0000");
    _rend->init();
    _rend->render();
    return 0;
}

int renderSpheres()
{
    FileReader _reader("./Data/PBR_NEW/simulation.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./render IBL.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile);
    auto _render = builder.buildRender();

    //render the window
    shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
    _rend->restart();
    _rend->setWorkingPath(".");
    _rend->setRotationDegree(180);
    _rend->setIniFile("./render IBL.ini");
    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
    _rend->setSaveOnFile(true);
    _rend->setShowWindow(true);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
    _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _rend->setTexturesForMesh(0, "./Data/PBR_NEW/", "rendering.bin");
    _rend->setTexturesForMesh(1, "./Data/PBR_NEW/", "rendering.bin");
    _rend->setRotationDegree(180);
    _rend->setImageDir("./images/");
    _rend->setRenderImgPrefix("spheres_0000");
    _rend->init();
    _rend->render();
    return 0;
}

int renderIBL_NEW()
{
    FileReader _reader("./data/IBL_Street/simulation.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./data/IBL_Street/render IBL.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile);
    builder.overrideIBLWorkingPath("./data/IBL_Street/");
    auto _render = builder.buildRender();

    //render the window
    shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
    _rend->setBackground(1, 1, 1, 0);
    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
    _rend->setSaveOnFile(true);
    _rend->setShowWindow(true);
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
    return 0;
}

int renderIBL_SKYBOX()
{
    FileReader _reader("./data/IBL_Street/simulation.bin");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./data/IBL_Street/render IBL-skybox.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile);
    builder.overrideIBLWorkingPath("./data/IBL_Street/");
    auto _render = builder.buildRender();

    auto end = high_resolution_clock::now();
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
    _rend->setTexturesForMesh(0, "./data/IBL_Street/", "rendering.bin");
    _rend->setTexturesForMesh(1, "./data/IBL_Street/", "rendering.bin");
    _rend->setRenderImgPrefix("IBL_Street_spheres_SkyBox_0000");
//    shared_ptr<vector<string>> backgroundImages = make_shared<vector<string>>();
//    backgroundImages->push_back("./data/sweater base.jpg");
//    backgroundImages->push_back("E:/Enrique/Programming/Kitsune project/Renderer/renderer/LibTester/01_albedo.png");
//    _rend->setBackgroundImages(backgroundImages);
    _rend->init();
    _rend->render();

    /*_rend->restart();

    _rend->setBackground(1, 1, 1, 0);
    _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
    _rend->setSaveOnFile(true);
    _rend->setShowWindow(true);
    _rend->setRotationDegree(180);
    _rend->setImageDir("./images/");
    _rend->renderAllUseViewPorts(false);

    _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
    _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
    _rend->setTexturesForMesh(0, "./Data/IBL_Street/", "rendering.bin");
    _rend->setTexturesForMesh(1, "./Data/IBL_Street/", "rendering.bin");
    _rend->setRenderImgPrefix("IBL_Street_spheres_SkyBox_0000");
//    backgroundImages->push_back("E:/Enrique/Programming/Kitsune project/Renderer/renderer/LibTester/01_albedo.png");
    backgroundImages = make_shared<vector<string>>();
    backgroundImages->push_back("./data/sweater01_normal_map.png");
    _rend->setBackgroundImages(backgroundImages);
    _rend->init();
    _rend->render();*/


    return 0;
}

void renderPBRandFitmap()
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

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./data/IBL_Street/render IBL-skybox.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile);
    auto _render = builder.buildRender();



//        _render->restart();
        //render the window
        shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
//        _rend->restart();
        _rend->setIniFile("./data/tensionserror/render.ini");
        _rend->setWorkingPath(".");
        _rend->setBackground(1, 1, 1, 0);
        _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
        _rend->setSaveOnFile(true);
        _rend->setShowWindow(true);
        _rend->setRotationDegree(180);
        _rend->setImageDir("./images/");
        _rend->renderAllUseViewPorts(false);

        _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setTexturesForMesh(0, "./data/tensionserror/", "rendering.bin");
        _rend->setRenderImgPrefix("tensionserrorMulti_pbr_0000");
//        shared_ptr<vector<string>> backgroundImages = make_shared<vector<string>>();
//        backgroundImages->push_back("./background.jpg");
//    backgroundImages->push_back("E:/Enrique/Programming/Kitsune project/Renderer/renderer/LibTester/01_albedo.png");
//        _rend->setBackgroundImages(backgroundImages);
        _rend->init();
        _rend->render();

        _rend->setRendererType(RENDERER_TYPE::RENDERER_COLOR_INTERPOLATION);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
        _rend->setTexturesForMesh(0, "./data/tensionserror/", "rendering.bin");
        _rend->setRenderImgPrefix("tensionserrorMulti_interpol_0000");
        _rend->render();

}


void renderAvatarWithShadows()
{
    FileReader _reader("./data/garments/avatar pies modificados.gmt");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    FileReader _reader1("./data/garments/507478.gmt");
    _reader1.setData(data);
    _reader1.readAll();

    FileReader _reader2("./data/garments/507487.gmt");
    _reader2.setData(data);
    _reader2.readAll();

    FileReader _reader3("./data/garments/507497.gmt");
    _reader3.setData(data);
    _reader3.readAll();

    FileReader _reader4("./data/garments/507499.gmt");
    _reader4.setData(data);
    _reader4.readAll();


//    data->getMeshManager()->getMesh(1)->getElements()->at(0)->setTextureId(1);
//    data->getMeshManager()->getMesh(2)->getElements()->at(0)->setTextureId(1);
//    data->getMeshManager()->getMesh(3)->getElements()->at(0)->setTextureId(1);
//    data->getMeshManager()->getMesh(4)->getElements()->at(0)->setTextureId(1);

    RenderBuilder builder;
    builder.setWorkingPath(".");
    builder.setIniFile("./data/IBL_Street/render IBL-skybox.ini");
    builder.setRotationDegree(180);
    builder.setLogger(loggerFile);
    auto _render = builder.buildRender();

    {

//        _render->restart();
        //render the window
        shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
//        _rend->restart();
        _rend->setIniFile("./data/IBL_Street/render IBL-skybox.ini");
        _rend->setWorkingPath(".");
        _rend->setBackground(1, 1, 1, 0);
        _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
        _rend->setSaveOnFile(true);
        _rend->setShowWindow(true);
        _rend->setRotationDegree(180);
        _rend->setImageDir("./images/");
        _rend->renderAllUseViewPorts(false);

        _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setTexturesForMesh(0, "./data/garments/", "Mulato.avatar_shader");
        _rend->setRenderModelForMesh(1, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setRenderModelForMesh(2, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setRenderModelForMesh(3, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setRenderModelForMesh(4, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setTexturesForMesh(1, "./data/garments/texturas/507478/", "rendering.bin");
        _rend->setTexturesForMesh(2, "./data/garments/texturas/507487/", "rendering.bin");
        _rend->setTexturesForMesh(3, "./data/garments/texturas/507497/", "rendering.bin");
        _rend->setTexturesForMesh(4, "./data/garments/texturas/507499/", "rendering.bin");



        _rend->setRenderImgPrefix("tensionserrorMulti_pbr_0000");
        shared_ptr<vector<string>> backgroundImages = make_shared<vector<string>>();
//        backgroundImages->push_back("./background.jpg");
//    backgroundImages->push_back("E:/Enrique/Programming/Kitsune project/Renderer/renderer/LibTester/01_albedo.png");
//        _rend->setBackgroundImages(backgroundImages);
        _rend->init();
        _rend->render();
    }

    {

        _render->restart();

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


        //render the window
        shared_ptr<RenderInterface> _rend = std::dynamic_pointer_cast<RenderInterface>(_render);
//        _rend->restart();
        _rend->setIniFile("./data/tensionserror/render.ini");
        _rend->setWorkingPath(".");
        _rend->setBackground(1, 1, 1, 0);
        _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
        _rend->setSaveOnFile(true);
        _rend->setShowWindow(true);
        _rend->setRotationDegree(180);
        _rend->setImageDir("./images/");
        _rend->renderAllUseViewPorts(false);

        _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
        _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
        _rend->setTexturesForMesh(0, "./data/tensionserror/", "rendering.bin");
        _rend->setRenderImgPrefix("tensionserrorMulti_pbr_1000");
//        shared_ptr<vector<string>> backgroundImages = make_shared<vector<string>>();
//        backgroundImages->push_back("./background.jpg");
//    backgroundImages->push_back("E:/Enrique/Programming/Kitsune project/Renderer/renderer/LibTester/01_albedo.png");
//        _rend->setBackgroundImages(backgroundImages);
        _rend->init();
        _rend->render();

        {
            _render->restart();
            _rend->setIniFile("./data/tensionserror/render.ini");
            _rend->setWorkingPath(".");
            _rend->setBackground(1, 1, 1, 0);
            _rend->setMesh(_reader.getData()->getMeshManager()->getMeshes());
            _rend->setSaveOnFile(true);
            _rend->setShowWindow(true);
            _rend->setRotationDegree(180);
            _rend->setImageDir("./images/");
            _rend->renderAllUseViewPorts(false);

            _rend->setRendererType(RENDERER_TYPE::RENDERER_COLOR_INTERPOLATION);
            _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
            _rend->setTexturesForMesh(0, "./data/tensionserror/", "rendering.bin");
            _rend->setRenderImgPrefix("tensionserrorMulti_interpol_2000");
//        shared_ptr<vector<string>> backgroundImages = make_shared<vector<string>>();
//        backgroundImages->push_back("./background.jpg");
//    backgroundImages->push_back("E:/Enrique/Programming/Kitsune project/Renderer/renderer/LibTester/01_albedo.png");
//        _rend->setBackgroundImages(backgroundImages);
            _rend->init();
            _rend->render();

            {
                _render->restart();
                FileReader reader("./Data/minifalda/minifalda.bin");
                shared_ptr<Data> data = make_shared<Data>();
                reader.setData(data);
                reader.readAll();

                _rend->setMesh(reader.getData()->getMeshManager()->getMeshes());
                _rend->setShowWindow(true);
                _rend->setSaveOnFile(true);
                _rend->setImageDir("./images/");
                _rend->setRenderImgPrefix("pbr_0000");
                _rend->setIniFile("./data/tensionserror/render.ini");
                _rend->setWorkingPath(".");
                _rend->setBackground(1, 1, 1, 0);
                _rend->setRotationDegree(180);
                _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
                _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
                _rend->setTexturesForMesh(0, "./Data/minifalda/minifalda.shader/", "minifalda.shd");
                _rend->init();
                _rend->render();

            }

            _rend->restart();
            {
                auto data = make_shared<Data>();
                FileReader reader("./data/debug/shirt/mesh.gmt");
                reader.setData(data);
                reader.readAll();

                FileReader reader2("./data/debug/pants/mesh.gmt");
                reader2.setData(data);
                reader2.readAll();

                FileReader reader1("./data/debug/avatar.gmt");
                reader1.setData(data);
                reader1.readAll();

                int amount;
                ifstream file("./data/debug/shirt/tensions.txt");

                file >> amount;
                reader.getData()->getMeshManager()->getMesh(0)->getMesh()->setTensionValuesQtty(amount);
                float tens;
                for (int i = 0; i < amount; i++) {
                    file >> tens;
                    data->getMeshManager()->getMesh(0)->getMesh()->addTensionValue(tens);
                }

                ifstream file1("./data/debug/pants/tensions.txt");

                file1 >> amount;
                reader.getData()->getMeshManager()->getMesh(1)->getMesh()->setTensionValuesQtty(amount);
                for (int i = 0; i < amount; i++) {
                    file1 >> tens;
                    data->getMeshManager()->getMesh(1)->getMesh()->addTensionValue(tens);
                }

                data->getMeshManager()->getMesh(0)->getElements()->at(0)->setTextureId(1);
                data->getMeshManager()->getMesh(1)->getElements()->at(0)->setTextureId(1);
                data->getMeshManager()->getMesh(2)->getElements()->at(0)->setTextureId(1);


                _rend->setIniFile("./data/IBL_Street/render IBL-skybox.ini");
                _rend->setShowWindow(true);
                _rend->setSaveOnFile(true);
                _rend->setExportToMemory(true);
                _rend->setImageDir("./images/");
                _rend->setRenderImgPrefix("pbr_3000");
                _rend->setMesh(reader.getData()->getMeshManager()->getMeshes());
                _rend->setTexturesForMesh(0, "./data/debug/shirt/", "rendering.bin");
                _rend->setTexturesForMesh(1, "./data/debug/pants/", "rendering.bin");
                _rend->setTexturesForMesh(2, "./data/debug/", "Mulato.avatar_shader");

                _rend->setRendererType(RENDERER_TYPE::RENDERER_PRB);
                _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_PBR);
                _rend->setRenderModelForMesh(1, RENDER_MODEL_TYPE::RENDER_PBR);
                _rend->setRenderModelForMesh(2, RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
                _rend->init();
                _rend->render();

                _rend->setRendererType(RENDERER_TYPE::RENDERER_COLOR_INTERPOLATION);
                _rend->setRenderModelForMesh(0, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
                _rend->setRenderModelForMesh(1, RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
                _rend->setRenderModelForMesh(2, RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
                _rend->render();
            }
        }


    }
}

int main(int argc, char**argv)
{
//    for (int i=0; i<20; i++)
//    {
//        renderCamisaAOV2();
//        renderMinifalda();
//    return renderOverall();
//        renderTestTensionsError();
//        renderFullShirtPants1();
//    renderSpheres();
//    renderIBL_NEW();
//    renderIBL_SKYBOX();
//    renderPBRandFitmap();
    renderAvatarWithShadows();
//        renderMuke2();
//        renderAvatarMulato();
//        renderMinifalda2();
//        renderOverol();
//    }
    return 0;
}


