#include "ImageExport.h"


namespace scraphat::render::vulkan::image
{
			ImageExport::ImageExport()
			{

			}

			ImageExport::ImageExport(shared_ptr<Globals> globals)
			{
				_globals = globals;
			}

			void ImageExport::setLogger(shared_ptr<spdlog::logger> log)
			{
				_logger = log;
			}

			void ImageExport::setFilename(string filename)
			{
				_filename = filename;
			}

			void ImageExport::setImageExport(IMAGE_EXPORT type)
			{
				_exportImageType = type;
			}

			void ImageExport::retrieveTextureAttr()
			{
                // Get layout of the image (including row pitch)
                vk::ImageSubresource subResource {vk::ImageAspectFlagBits::eColor, 0, 0 };
                _globals->getCore()->vkDevice.getImageSubresourceLayout(_inputTexture->image->vkImage,
                                                                        &subResource,
                                                                        &_subResourceLayout);

                // Map image memory so we can start copying from it
                vmaMapMemory(_globals->getCore()->vmaAllocator, _inputTexture->image->memoryAllocation, (void**)&_texturePtr);
                _texturePtr += _subResourceLayout.offset;
			}

			void ImageExport::setTexture(shared_ptr<RecordedImageExport> texture)
			{
				_inputTexture = texture;

                retrieveTextureAttr();
			}

            shared_ptr<RecordedImageExport> ImageExport::getTexture()
			{
				return _inputTexture;
			}

			void ImageExport::unmapResources()
			{
                vmaUnmapMemory(_globals->getCore()->vmaAllocator, _inputTexture->image->memoryAllocation);
			}
		}