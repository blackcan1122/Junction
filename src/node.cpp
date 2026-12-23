#include "node.hpp"

Node::Node(std::string NodeName)
{
	SetDisplayName(NodeName);
}

void Node::Initialize()
{
	SetTickGroup(ETickGroup::PostTick);
	Super::Initialize();
}

void Node::Tick(float deltaTime)
{
	Super::Tick(deltaTime);
}

void Node::ConnectToNode(SoftObjectPath<Node> OtherNode)
{
	Connections.push_back(OtherNode);
	if (auto OtherNodePtr = OtherNode.TryLoad())
	{
		OtherNodePtr->Connections.push_back(SoftObjectPath<Node>(GetName()));
	}
}
