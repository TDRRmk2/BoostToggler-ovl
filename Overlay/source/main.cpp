#define TESLA_INIT_IMPL // If you have more than one file using the tesla header, only define this in the main one
#include <tesla.hpp>    // The Tesla Header
#include <dirent.h>
#include <nxExt.h>

#define BOOST_MODE_STR "Boost mode is "

char BoostStr[24] = BOOST_MODE_STR "???";

class BoostTogglerMenu : public tsl::Gui
{
public:
	BoostTogglerMenu(u8 arg1, u8 arg2, bool arg3) {}

	// Called when this Gui gets loaded to create the UI
	// Allocate all elements on the heap. libtesla will make sure to clean them up when not needed anymore
	virtual tsl::elm::Element* createUI() override
	{
		// A OverlayFrame is the base element every overlay consists of. This will draw the default Title and Subtitle.
		// If you need more information in the header or want to change it's look, use a HeaderOverlayFrame.
		auto frame = new tsl::elm::OverlayFrame("BoostToggler", APP_VERSION);

		// A list that can contain sub elements and handles scrolling
		auto list = new tsl::elm::List();
		
		list->addItem(new tsl::elm::CustomDrawer([](tsl::gfx::Renderer *renderer, s32 x, s32 y, s32 w, s32 h)
		{
			renderer->drawString(BoostStr, false, x, y+50, 20, renderer->a(0xFFFF));
		}), 150);

		auto *clickableListItem = new tsl::elm::ListItem("Toggle boost");
		clickableListItem->setClickListener([](u64 keys)
		{
			u32 perfConfig = 0;

			apmExtGetCurrentPerformanceConfiguration(&perfConfig);

			if ((keys & HidNpadButton_A))
			{
				apmExtSysSetCpuBoostMode( apmExtIsCPUBoosted(perfConfig) ? ApmCpuBoostMode_Normal : ApmCpuBoostMode_FastLoad );

				return true;
			}

			return false;
		});
		list->addItem(clickableListItem);

		// Add the list to the frame for it to be drawn
		frame->setContent(list);
        
		// Return the frame to have it become the top level element of this Gui
		return frame;
	}

	// Called once every frame to update values
	virtual void update() override
	{
		u32 perfConfig = 0;

		apmExtGetCurrentPerformanceConfiguration(&perfConfig);

		sprintf(BoostStr, "%s%s", BOOST_MODE_STR, apmExtIsCPUBoosted(perfConfig) ? "enabled" : "disabled");
	}

	// Called once every frame to handle inputs not handled by other UI elements
	virtual bool handleInput(u64 keysDown, u64 keysHeld, const HidTouchState &touchPos, HidAnalogStickState joyStickPosLeft, HidAnalogStickState joyStickPosRight) override
	{
		if (keysDown & HidNpadButton_B)
		{
			tsl::goBack();
			return true;
		}

		return false;   // Return true here to signal the inputs have been consumed
	}
};

class BoostTogglerOverlay : public tsl::Overlay
{
public:
	// libtesla already initialized fs, hid, pl, pmdmnt, hid:sys and set:sys
	virtual void initServices() override
	{
		apmExtInitialize();
	}  // Called at the start to initialize all services necessary for this Overlay
	
	virtual void exitServices() override
	{
		apmExtExit();
	}  // Called at the end to clean up all services previously initialized

	virtual void onShow() override {}    // Called before overlay wants to change from invisible to visible state
	
	virtual void onHide() override {}    // Called before overlay wants to change from visible to invisible state

	virtual std::unique_ptr<tsl::Gui> loadInitialGui() override
	{
		return initially<BoostTogglerMenu>(1, 2, true);  // Initial Gui to load. It's possible to pass arguments to it's constructor like this
	}
};

int main(int argc, char **argv) {
    return tsl::loop<BoostTogglerOverlay>(argc, argv);
}
