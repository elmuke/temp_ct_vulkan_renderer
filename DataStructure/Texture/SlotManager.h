#pragma once
#include "Texture/TextureSlot.h"
using namespace std;

/*
Slot manager to manage all the slots of the Texture File
*/
class SlotManager
{
private:
	TextureSlot::SVectorPtr _slots;

	int _slotNumber;

public:
	typedef shared_ptr<SlotManager> SPtr;

	SlotManager();

	//adds the slot 
	void addSlot(TextureSlot::SPtr slot);

	//get the slot
	TextureSlot::SPtr getSlot(int position);

	//set the amount of slots
	void setSlotQtty(int number);

	//return the amount of slots.
	int getSlotQtty();
};

