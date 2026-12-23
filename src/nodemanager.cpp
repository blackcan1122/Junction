#include "nodemanager.hpp"
#include "Base/GameMode.h"

NodeManager::NodeManager(GraphicSubSystem& GSS, ControlSubSystem& CSS)
	: GSS(GSS), CSS(CSS)
{
}

void NodeManager::Initialize()
{
}

void NodeManager::Tick(float deltaTime)
{
	std::unordered_map<SoftObjectPath<Node>, std::vector<Sonar::Vector2>> ForceMap;
	std::unordered_map<SoftObjectPath<Node>, Sonar::Vector2> FuturePositions;
	auto Width = GSS.GetScreenWidth();
	auto Height = GSS.GetScreenHeight();
	auto MP = CSS.GetMousePosition();

	Sonar::Vector2 MidPoint = { Width / 2.0f, Height / 2.0f };
	float Radius = 2.f;
	auto AngleIncrement = 2.0f * 3.14159265358979323846f / Nodes.size();

	auto NumNodes = Nodes.size();
	for (size_t i = 0; i < NumNodes; ++i)
	{
		auto& NodePath = Nodes[i];
		if (NodePositions.find(NodePath) == NodePositions.end())
		{
			auto X = MidPoint.x + Radius / 2.0f * cos(i * AngleIncrement);
			auto Y = MidPoint.y + Radius / 2.0f * sin(i * AngleIncrement);
			NodePositions[NodePath] = { X, Y };
		}
	}

	for (auto& NodePath : Nodes)
	{
		for (auto& OtherNodePath : Nodes)
		{
			if (NodePath == OtherNodePath)
			{
				continue;
			}

			auto NodePtr = NodePath.TryLoad();
			auto OtherNodePtr = OtherNodePath.TryLoad();

			if (NodePtr && OtherNodePtr)
			{
				Sonar::Vector2 NodePosition = NodePositions[NodePath];
				Sonar::Vector2 OtherNodePosition = NodePositions[OtherNodePath];
				Sonar::Vector2 Delta = { OtherNodePosition.x - NodePosition.x, OtherNodePosition.y - NodePosition.y };

				float Distance = sqrt(Delta.x * Delta.x + Delta.y * Delta.y);



				float DistanceError = Distance - DESIRED_DISTANCE;
				float Correction = DistanceError * 0.1f;

				if (NodePtr->Connections.end() == std::find(NodePtr->Connections.begin(), NodePtr->Connections.end(), OtherNodePath)
					)
				{
					if (DistanceError > 0.f)
					{
						continue;
					}

				}
				else
				{
					DistanceError = Distance - CONNECTED_NODE_DISTANCE;
					Correction = DistanceError * 0.001f;
				}
				
				if (Distance == 0.f)
				{
					continue;
				}

				Sonar::Vector2 ForceDirection = { Delta.x / Distance, Delta.y / Distance };
				Sonar::Vector2 Force = { ForceDirection.x * Correction, ForceDirection.y * Correction };
				ForceMap[NodePath].push_back(Force);
			}
		}

		Sonar::Vector2 FuturePosition = NodePositions[NodePath];
		Sonar::Vector2 TotalForce = { 0.0f, 0.0f };
		for (const auto& Force : ForceMap[NodePath])
		{
			TotalForce.x += Force.x;
			TotalForce.y += Force.y;
		}
		FuturePosition.x += TotalForce.x;
		FuturePosition.y += TotalForce.y;


		FuturePositions[NodePath] = FuturePosition;
	}
	
	for (auto& [NodePath, FuturePosition] : FuturePositions)
	{
		if (auto NodePtr = NodePath.TryLoad())
		{
			NodePositions[NodePath] = FuturePosition;
			
			Sonar::Vector2 MPDelta = { MP.x - FuturePosition.x, MP.y - FuturePosition.y };
			if (sqrt(MPDelta.x * MPDelta.x + MPDelta.y * MPDelta.y) < 10.f)
			{
				GSS.DrawCircle(FuturePosition.x, FuturePosition.y, 10.f, Sonar::RED);
			}
			else
			{
				GSS.DrawCircle(FuturePosition.x, FuturePosition.y, 10.f, Sonar::WHITE);
			}
			
			GSS.DrawText(NodePtr->GetDisplayName().c_str(), FuturePosition.x - 20.f, FuturePosition.y - 40.f, 20.f, Sonar::GREEN);
			for (auto& ConnectedNodePath : NodePtr->Connections)
			{
				if (auto ConnectedNodePtr = ConnectedNodePath.TryLoad())
				{
					auto it = NodePositions.find(ConnectedNodePath);
					if (it != NodePositions.end())
					{
						Sonar::Vector2 ConnectedNodePosition = it->second;
						GSS.DrawLine(FuturePosition.x, FuturePosition.y, ConnectedNodePosition.x, ConnectedNodePosition.y, Sonar::WHITE);
					}
				}
			}
		}
	}
}

void NodeManager::AddNode(SoftObjectPath<Node> Node)
{
	Nodes.push_back(Node);
}
