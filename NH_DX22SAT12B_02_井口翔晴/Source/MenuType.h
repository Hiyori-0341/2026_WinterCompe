#pragma once

enum class MenuPage
{
	Main,
	Inventory,
	Options,
};

// InputManager‚Å“ü—Í‚ğó‚¯æ‚é‚½‚ß‚Ì\‘¢‘Ì
struct MenuInput
{
	bool toggle = false;
	bool up = false;
	bool down = false;
	bool cancel = false;
};