#pragma once

// Logical actions shared by keyboard and the first XInput controller.
enum class InputAction
{
    Fire,
    Reload,
	Dash,
    Decide, 
    Cancel,
    Pause, 
    Up,
    Down,
    Left,
    Right,
    Reset,
	Interact,
};

enum class DebugKey
{ 
    ToggleDebugGui ,
    DamagePlayer,
    HealPlayer,
    NextFloor
};
