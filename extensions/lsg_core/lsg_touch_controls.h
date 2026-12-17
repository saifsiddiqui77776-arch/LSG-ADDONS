#ifndef LSG_TOUCH_CONTROLS_H
#define LSG_TOUCH_CONTROLS_H

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/touch_screen_button.hpp>

namespace godot {

class LSGTouchControls : public Node2D {
	GDCLASS(LSGTouchControls, Node2D)

	Vector<TouchScreenButton *> buttons;

	void _layout_buttons();

protected:
	static void _bind_methods() {}

public:
	void _ready() override;
};

void lsg_touch_controls_register_types();

} // namespace godot

#endif // LSG_TOUCH_CONTROLS_H
