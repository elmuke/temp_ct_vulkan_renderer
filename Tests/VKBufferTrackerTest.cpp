//
// Created by Enrique on 05/02/2022.
//


#include <Core/VKBufferTracker.h>
#include <gtest/gtest.h>

using namespace std;
using namespace scraphat::render::vulkan;


struct VKBufferTrackerTester : testing::Test
{
    shared_ptr<VKBufferTracker> tracker = make_shared<VKBufferTracker>();


    VKBufferTrackerTester()
    {

    }

    ~VKBufferTrackerTester()
    {
    }
};


TEST_F(VKBufferTrackerTester, testGetSet)
{
    BufferConfiguration bufferConfiguration;


    for (int i=0; i<FB_BUFFER_SIZE; ++i)
    {
        EXPECT_EQ(tracker->getNewFBSlot(i), 0);
        EXPECT_EQ(tracker->getNewFBSlot(i), 1);
    }
    for (int i=0; i<GLOBAL_BUFFER_SIZE; ++i)
    {
        EXPECT_EQ(tracker->getNewGlobalSlot(i), 0);
        EXPECT_EQ(tracker->getNewGlobalSlot(i), 1);
    }

    tracker->copyCurrentState(bufferConfiguration);
    for (int i=0; i<FB_BUFFER_SIZE; ++i)
        EXPECT_EQ(bufferConfiguration.frameBufferConfig[i], 2);


    for (int i=0; i<GLOBAL_BUFFER_SIZE; ++i)
        EXPECT_EQ(bufferConfiguration.globalBufferConfig[i], 2);

}