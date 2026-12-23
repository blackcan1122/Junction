#pragma once

#include "Base/Core.h"
#include "node.hpp"
#include "Base/SoftObject.hpp"

#include "Rendering/GraphicSubSystem.hpp"
#include "Controls/ControlSubSystem.hpp"

struct HashableVector2
{
	Sonar::Vector2 Vec;
	HashableVector2(const Sonar::Vector2& InVec) : Vec(InVec) {}
	HashableVector2(float x, float y) : Vec({ x, y }) {}
	bool operator==(const HashableVector2& Other) const
	{
		return Vec.x == Other.Vec.x && Vec.y == Other.Vec.y;
	}
};

template<>
struct std::hash<HashableVector2>
{
	std::size_t operator()(const HashableVector2& HV) const
	{
		std::size_t h1 = std::hash<float>{}(HV.Vec.x);
		std::size_t h2 = std::hash<float>{}(HV.Vec.y);
		return h1 ^ (h2 << 1);
	}
};

class NodeManager : public Object
{
	AUTOBODY(NodeManager, Object)
public:
	NodeManager(GraphicSubSystem& GSS, ControlSubSystem& CSS);
	virtual void Initialize() override;
	virtual void Tick(float deltaTime) override;
	
	void AddNode(SoftObjectPath<Node> Node);
	std::vector<SoftObjectPath<Node>> Nodes;

private:
	GraphicSubSystem& GSS;
	ControlSubSystem& CSS;

	Sonar::Rectangle AreaRect{ 100.f, 100.f, 600.f, 600.f };

	std::unordered_map<SoftObjectPath<Node>, Sonar::Vector2> NodePositions;
	float RepulsionStrength = 50.f;
	float GravityStrength = 0.0001f;
	float MaxStep = 2.f;

};