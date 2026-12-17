#include "lsg_actor.h"

#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/vector3.hpp>

using namespace godot;

void LSGActor::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_components"), &LSGActor::get_components);
	ClassDB::bind_method(D_METHOD("add_component", "component_class"), &LSGActor::add_component);
}

Array LSGActor::get_components() const {
	Array components;
	for (int32_t i = 0; i < get_child_count(); i++) {
		Node *child = get_child(i);
		if (Object::cast_to<LSGActorComponent>(child) != nullptr) {
			components.push_back(child);
		}
	}
	return components;
}

Node *LSGActor::add_component(const StringName &p_component_class) {
	if (!ClassDB::can_instantiate(p_component_class)) {
		return nullptr;
	}
	Object *instance = ClassDB::instantiate(p_component_class);
	Node *component = Object::cast_to<Node>(instance);
	if (component == nullptr || Object::cast_to<LSGActorComponent>(component) == nullptr) {
		if (instance != nullptr) {
			memdelete(instance);
		}
		return nullptr;
	}
	add_child(component);
	return component;
}

void LSGActorComponent::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_active", "active"), &LSGActorComponent::set_active);
	ClassDB::bind_method(D_METHOD("is_active"), &LSGActorComponent::is_active);
	ClassDB::bind_method(D_METHOD("get_actor"), &LSGActorComponent::get_actor);
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "active"), "set_active", "is_active");
}

void LSGActorComponent::set_active(bool p_active) {
	active = p_active;
	set_process(active);
	set_physics_process(active);
}

bool LSGActorComponent::is_active() const {
	return active;
}

LSGActor *LSGActorComponent::get_actor() const {
	Node *ancestor = get_parent();
	while (ancestor != nullptr) {
		LSGActor *actor = Object::cast_to<LSGActor>(ancestor);
		if (actor != nullptr) {
			return actor;
		}
		ancestor = ancestor->get_parent();
	}
	return nullptr;
}

void LSGCharacter::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_move_speed", "speed"), &LSGCharacter::set_move_speed);
	ClassDB::bind_method(D_METHOD("get_move_speed"), &LSGCharacter::get_move_speed);
	ClassDB::bind_method(D_METHOD("set_jump_velocity", "speed"), &LSGCharacter::set_jump_velocity);
	ClassDB::bind_method(D_METHOD("get_jump_velocity"), &LSGCharacter::get_jump_velocity);
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "move_speed", PROPERTY_HINT_RANGE, "0.0,20.0,0.1"), "set_move_speed", "get_move_speed");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "jump_velocity", PROPERTY_HINT_RANGE, "0.0,15.0,0.1"), "set_jump_velocity", "get_jump_velocity");
}

void LSGCharacter::_ready() {
	set_physics_process(true);
}

void LSGCharacter::_physics_process(double p_delta) {
	Input *input = Input::get_singleton();
	if (input == nullptr) {
		return;
	}
	float horizontal = input->get_action_strength("lsg_move_right") - input->get_action_strength("lsg_move_left");
	float forward = input->get_action_strength("lsg_move_back") - input->get_action_strength("lsg_move_forward");
	Vector3 direction(horizontal, 0.0f, forward);
	if (direction.length_squared() > 1.0f) {
		direction = direction.normalized();
	}
	Vector3 current_velocity = get_velocity();
	current_velocity.x = direction.x * move_speed;
	current_velocity.z = direction.z * move_speed;
	if (is_on_floor()) {
		if (input->is_action_just_pressed("lsg_jump")) {
			current_velocity.y = jump_velocity;
		} else if (current_velocity.y < 0.0f) {
			current_velocity.y = 0.0f;
		}
	} else {
		current_velocity.y -= gravity * static_cast<float>(p_delta);
	}
	set_velocity(current_velocity);
	move_and_slide();
}

void LSGCharacter::set_move_speed(float p_speed) {
	move_speed = p_speed;
}

float LSGCharacter::get_move_speed() const {
	return move_speed;
}

void LSGCharacter::set_jump_velocity(float p_speed) {
	jump_velocity = p_speed;
}

float LSGCharacter::get_jump_velocity() const {
	return jump_velocity;
}

void LSGGameMode::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_default_pawn_scene", "scene"), &LSGGameMode::set_default_pawn_scene);
	ClassDB::bind_method(D_METHOD("get_default_pawn_scene"), &LSGGameMode::get_default_pawn_scene);
	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "default_pawn_scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_default_pawn_scene", "get_default_pawn_scene");
}

void LSGGameMode::set_default_pawn_scene(const Ref<PackedScene> &p_scene) {
	default_pawn_scene = p_scene;
}

Ref<PackedScene> LSGGameMode::get_default_pawn_scene() const {
	return default_pawn_scene;
}

namespace godot {

void lsg_core_register_types() {
	GDREGISTER_CLASS(LSGActor);
	GDREGISTER_CLASS(LSGActorComponent);
	GDREGISTER_CLASS(LSGPawn);
	GDREGISTER_CLASS(LSGCharacter);
	GDREGISTER_CLASS(LSGPlayerController);
	GDREGISTER_CLASS(LSGPlayerStart);
	GDREGISTER_CLASS(LSGGameMode);
}

} // namespace godot
