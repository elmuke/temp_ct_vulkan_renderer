#include "TextureSectionReader.h"

TextureSectionReader::TextureSectionReader(shared_ptr<ifstream> file, Data::SPtr data):
	SectionReader(file,data)
{

}

void TextureSectionReader::fill()
{
	readSectionSize();

	//instantiating the buffered reader
	_buffer = make_unique<FileBuffer>(_sectionSize);
	char* buffer = _buffer->getBufferToStore();

	//read the full section..
	_file->read(buffer, sizeof(char) * _sectionSize);

	_meshId = _buffer->readUnsignedInt();
	_elementsQtty = _buffer->readUnsignedInt();

	int meshIdx = _objectT->getMeshManager()->getMeshIdx(_meshId);
	auto mesh = _objectT->getMeshManager()->getMesh(meshIdx);

	for (unsigned int i = 0; i < _elementsQtty; i++)
	{
		unsigned int textId = _buffer->readUnsignedInt();
		mesh->getElement(i)->setTextureId(textId);
	}
}

Data::SPtr TextureSectionReader::getDS()
{
	return _objectT;
};