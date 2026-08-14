//
// Created by Enrique on 05/02/2022.
//



#include <Core/VKDescriptorTracker.h>
#include <gtest/gtest.h>

using namespace std;
using namespace scraphat::render::vulkan;

struct VKDescriptorTrackerTester : testing::Test
{
    shared_ptr<VKDescriptorTracker> tracker = make_shared<VKDescriptorTracker>();


    VKDescriptorTrackerTester()
    {

    }

    ~VKDescriptorTrackerTester()
    {
    }
};



TEST_F(VKDescriptorTrackerTester, testGetSet)
{
    DescConfig descConfig;


    for (int i=0; i<DESCRIPTOR_SETS_SIZE; ++i)
    {
        EXPECT_EQ(tracker->getNewSlot(i), 1);
        EXPECT_EQ(tracker->getNewSlot(i), 2);
    }

    tracker->copyCurrentState(descConfig);
    for (int i=0; i<DESCRIPTOR_SETS_SIZE; ++i)
        EXPECT_EQ(descConfig.slots[i], 2);

}