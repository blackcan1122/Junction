#pragma once

#include "Base/Core.h"
#include "Base/SoftObject.hpp"
#include "Base/Object.hpp"


class Node : public Object
{
	AUTOBODY(Node, Object)
public:
	Node(std::string NodeName);
	virtual void Initialize() override;
	virtual void Tick(float deltaTime) override;

	void ConnectToNode(SoftObjectPath<Node> OtherNode);

	static void ConnectNodes(SoftObjectPath<Node> NodeA, SoftObjectPath<Node> NodeB)
	{
		if (auto NodeAPtr = NodeA.TryLoad())
		{
			NodeAPtr->Connections.push_back(NodeB);
		}
		if (auto NodeBPtr = NodeB.TryLoad())
		{
			NodeBPtr->Connections.push_back(NodeA);
		}
	}
	
	std::vector<SoftObjectPath<Node>> Connections;
	
};