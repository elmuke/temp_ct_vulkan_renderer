#include "FileReader.h"
#include <cstring>

FileReader::FileReader(string filename)
{
	try
	{
		_file = make_shared<ifstream>(filename, std::ios::in | std::ios::binary);
		_filename = filename;
		_data = make_shared<Data>();

		if (!_file->is_open())
		{
			throw "FileReader: Cannot open input file";
		}
	}
	catch (exception e)
	{
		throw e;
	}
}

void FileReader::readSections()
{
	//read file version
	_file->read(&_fileVersion, 1);

	//read amount of sections
	_file->read(&_amountSections, 1);

	//read file size
	char temp[5];
	memset(temp, 0, 5);

	_file->read(temp, 4);
	_fileSize = StrConverter::getUnsignedInt(temp);

	for (int i = 0; i < _amountSections; i++)
	{
		//read section type
		_file->read(&_sectionType, 1);

		unsigned int sectionSize = 0;
		BinaryMeshReader meshReader(_file);
		TextureSectionReader textureReader(_file, _data);
		char* tempR;

		switch((unsigned char)_sectionType)
		{
		//mesh type
		case 1:
			//setting up a reference to opened file
			meshReader.fill();
			_data->getMeshManager()->addMesh(meshReader.getDS());
			break;

		//mesh type
		case 6:
			//setting up a reference to opened file
			textureReader.fill();
			break;

		default:
			_file->read(temp, 4);
			sectionSize = StrConverter::getUnsignedInt(temp);
			tempR = new char[sectionSize+1];
			_file->read(tempR, sectionSize);
			delete tempR;
		}
	}
}

void FileReader::setData(shared_ptr<Data> data)
{
	_data = data;
}

shared_ptr<Data> FileReader::getData()
{
	return _data;
}

void FileReader::readHeader()
{
	_file->read(_header, 5);
	_header[5] = '\0';

	if (strcmp(_header, "SHGMT") > 0)
	{
		throw new exception();
	}
}

void FileReader::readAll()
{
	readHeader();
	readSections();
}