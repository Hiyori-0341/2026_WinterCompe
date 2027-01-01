#pragma once

enum class MenuPage
{
	Main,
	Inventory,
	Options,
	ItemAction,
	Status,
	Exit,
    Suspend,
};

// InputManager‚Å“ü—Í‚ğó‚¯æ‚é‚½‚ß‚Ì\‘¢‘Ì
struct MenuInput
{
	bool toggle = false;
	bool up = false;
	bool down = false;
	bool left = false;
	bool right = false;

	bool cancel = false;
	bool decide = false;
};