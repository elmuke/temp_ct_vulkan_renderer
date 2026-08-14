#include "SlotManager.h"

SlotManager::SlotManager()
{
	_slots = make_shared<vector<TextureSlot::SPtr>>();

	_slotNumber = 0;
}

void SlotManager::addSlot(TextureSlot::SPtr slot)
{
	_slots->push_back(slot);
}

TextureSlot::SPtr SlotManager::getSlot(int position)
{
	return _slots->at(position);
}

void SlotManager::setSlotQtty(int number)
{
	_slotNumber = number;
	_slots->reserve(_slotNumber);
}

int SlotManager::getSlotQtty()
{
	if (_slots->size() > _slotNumber)
		_slotNumber = (int)_slots->size();

	return _slotNumber;
}