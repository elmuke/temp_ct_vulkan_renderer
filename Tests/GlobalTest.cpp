//
// Created by Enrique on 05/02/2022.
//


#include <Core/Globals.h>
#include <gtest/gtest.h>
#include <spdlog/sinks/basic_file_sink.h>

using namespace std;
using namespace scraphat::render::vulkan;
using namespace spdlog;

struct GlobalTester : testing::Test
{
    shared_ptr<Globals> global = make_shared<Globals>();


    GlobalTester()
    {

    }

    ~GlobalTester()
    {
    }
};


TEST_F(GlobalTester, testGetSet)
{

    shared_ptr<spdlog::logger> loggerFile = spdlog::basic_logger_mt("GlobalRender", "log.txt");
    shared_ptr<VKCore> core = make_shared<VKCore>();
    shared_ptr<VKResources> res = make_shared<VKResources>(core);
    global->setLogger(loggerFile);
    global->setCore(core);
    global->setResources(res);
    global->setWorkingPath("./");

    EXPECT_EQ(global->getCore(), core);
    EXPECT_EQ(global->getResources(), res);
    EXPECT_EQ(global->getLogger(), loggerFile);
    EXPECT_EQ(global->getWorkingPath(), "./");

}
