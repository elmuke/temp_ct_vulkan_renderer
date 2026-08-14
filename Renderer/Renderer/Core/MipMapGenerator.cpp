//
// Created by Enrique on 15/05/2022.
//

#include "MipMapGenerator.h"
namespace scraphat::render::vulkan
{

    MipMapGenerator::MipMapGenerator(shared_ptr<Globals> globals) :
            _command(globals->getResources()->getFactory())
    {
        _globals = globals;
    }

    void MipMapGenerator::setMips(int amountMips)
    {
        _amountMips = amountMips;
    }

    void MipMapGenerator::setImage(AllocatedImage mipImage)
    {
        _mipMapImage = mipImage;
        if (_mipMapImage.range.levelCount == 1)
            throw std::runtime_error("Input image have not been created with mips");
    }

    void MipMapGenerator::generate()
    {


        // Check if image format supports linear blitting
        vk::FormatProperties formatProperties = _globals->getCore()->vkPhysicalDevice.getFormatProperties(_mipMapImage.vkFormat);
        if (!(formatProperties.optimalTilingFeatures & vk::FormatFeatureFlagBits::eSampledImageFilterLinear))
        {
            throw std::runtime_error("texture image format does not support linear blitting!");
        }

        _command.beginImmediateSend();

        _barrier.image = _mipMapImage.vkImage;
        _barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        _barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        _barrier.subresourceRange.aspectMask = vk::ImageAspectFlagBits::eColor;
        _barrier.subresourceRange.baseArrayLayer = 0;
        _barrier.subresourceRange.layerCount = _mipMapImage.range.layerCount;

        int32_t mipWidth = _mipMapImage.vkExtent.width;
        int32_t mipHeight = _mipMapImage.vkExtent.height;

        _barrier.subresourceRange.baseMipLevel = 0;
        _barrier.oldLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
        _barrier.newLayout = vk::ImageLayout::eTransferDstOptimal;
        _barrier.srcAccessMask = vk::AccessFlagBits::eShaderRead;
        _barrier.dstAccessMask = vk::AccessFlagBits::eTransferWrite;
        //update all mips of the image to be in corect layout
        _barrier.subresourceRange.levelCount = _amountMips;

        _command.bindImageBarrier(vk::PipelineStageFlagBits::eFragmentShader,
                                  vk::PipelineStageFlagBits::eTransfer,
                                  vk::DependencyFlagBits::eByRegion,
                                  _barrier);

        //the barrier will use only the current mip
        _barrier.subresourceRange.levelCount = 1;
        for (uint32_t i = 1; i < _amountMips; i++)
        {

            _barrier.subresourceRange.baseMipLevel = i - 1;
            _barrier.oldLayout = vk::ImageLayout::eTransferDstOptimal;
            _barrier.newLayout = vk::ImageLayout::eTransferSrcOptimal;
            _barrier.srcAccessMask = vk::AccessFlagBits::eTransferWrite;
            _barrier.dstAccessMask = vk::AccessFlagBits::eTransferRead;

            _command.bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                      vk::PipelineStageFlagBits::eTransfer,
                                      vk::DependencyFlagBits::eByRegion,
                                      _barrier);

            vk::ImageBlit blit{};
            blit.srcOffsets[0] = vk::Offset3D{0, 0, 0};
            blit.srcOffsets[1] = vk::Offset3D{mipWidth, mipHeight, 1};
            blit.srcSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
            blit.srcSubresource.mipLevel = i - 1;
            blit.srcSubresource.baseArrayLayer = 0;
            blit.srcSubresource.layerCount = _mipMapImage.range.layerCount;
            blit.dstOffsets[0] = vk::Offset3D{0, 0, 0};
            blit.dstOffsets[1] = vk::Offset3D{ mipWidth > 1 ? mipWidth / 2 : 1, mipHeight > 1 ? mipHeight / 2 : 1, 1 };
            blit.dstSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
            blit.dstSubresource.mipLevel = i;
            blit.dstSubresource.baseArrayLayer = 0;
            blit.dstSubresource.layerCount = _mipMapImage.range.layerCount;

            _command.getCommandBuffer().blitImage(_mipMapImage.vkImage, vk::ImageLayout::eTransferSrcOptimal,
                                                  _mipMapImage.vkImage, vk::ImageLayout::eTransferDstOptimal,
                                                  1,&blit,vk::Filter::eLinear);

            _barrier.oldLayout = vk::ImageLayout::eTransferSrcOptimal;
            _barrier.newLayout = vk::ImageLayout::eTransferDstOptimal;
            _barrier.srcAccessMask = vk::AccessFlagBits::eTransferRead;
            _barrier.dstAccessMask = vk::AccessFlagBits::eShaderRead;

            _command.bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                      vk::PipelineStageFlagBits::eFragmentShader,
                                      vk::DependencyFlagBits::eByRegion,
                                      _barrier);

            if (mipWidth > 1) mipWidth /= 2;
            if (mipHeight > 1) mipHeight /= 2;
        }

        _barrier.subresourceRange.baseMipLevel = 0;
        _barrier.subresourceRange.levelCount = _amountMips;
        _barrier.oldLayout = vk::ImageLayout::eTransferDstOptimal;
        _barrier.newLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
        _barrier.srcAccessMask = vk::AccessFlagBits::eTransferWrite;
        _barrier.dstAccessMask = vk::AccessFlagBits::eShaderRead;

        _command.bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                  vk::PipelineStageFlagBits::eFragmentShader,
                                  vk::DependencyFlagBits::eByRegion,
                                  _barrier);

        _command.endImmediateSend();
    }
}