#ifndef LSG_ACTOR_H
#define LSG_ACTOR_H

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/classes/marker3d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>

namespace godot {

class LSGActor : public Node3D {
	GDCLASS(LSGActor, Node3D)

protected:
	static void _bind_methods();

public:
	Array get_components() const;
	Node *add_component(const StringName &p_component_class);
};

class LSGActorComponent : public Node {
	GDCLASS(LSGActorComponent, Node)

	bool active = true;

protected:
	static void _bind_methods();

public:
	void set_active(bool p_active);
	bool is_active() const;
	LSGActor *get_actor() const;
};

class LSGPawn : public LSGActor {
	GDCLASS(LSGPawn, LSGActor)

protected:
	static void _bind_methods() {}
};

class LSGCharacter : public CharacterBody3D {
	GDCLASS(LSGCharacter, CharacterBody3D)

	float move_speed = 5.0f;
	float jump_velocity = 5.0f;
	float gravity = 9.8f;

protected:
	static void _bind_methods();

public:
	void _ready() override;
	void _physics_process(double p_delta) override;
	void set_move_speed(float p_speed);
	float get_move_speed() const;
	void set_jump_velocity(float p_speed);
	float get_jump_velocity() const;
};

class LSGPlayerController : public Node {
	GDCLASS(LSGPlayerController, Node)

protected:
	static void _bind_methods() {}
};

class LSGPlayerStart : public Marker3D {
	GDCLASS(LSGPlayerStart, Marker3D)

protected:
	static void _bind_methods() {}
};

class LSGGameMode : public Node {
	GDCLASS(LSGGameMode, Node)

	Ref<PackedScene> default_pawn_scene;

protected:
	static void _bind_methods();

public:
	void set_default_pawn_scene(const Ref<PackedScene> &p_scene);
	Ref<PackedScene> get_default_pawn_scene() const;
};

void lsg_core_register_types();

} // namespace godot

#endif // LSG_ACTOR_H
