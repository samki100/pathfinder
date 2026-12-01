#include "stdafx.h"
#include "MyGame.h"

bool Intersection(CVector a, CVector b, CVector c, CVector d, float& k1, float& k2);
bool Intersection(CVector a, CVector b, CVector c, CVector d);

//Dijkstra Algorithm
bool PathFind(vector<NODE>& graph, int nStart, int nGoal, vector<int>& path)
{
	path.clear();

	for (int i = 0; i < graph.size(); i++)
	{
		graph[i].costSoFar = FLT_MAX;
		graph[i].nConnection = -1;
		graph[i].open = false;
		graph[i].closed = false;
	}

		list<int> open;
		graph[nStart].costSoFar = 0;
		graph[nStart].open = true;
		open.push_back(nStart);

		bool foundGoal = false;

		while (!open.empty())
		{
			int current = *min_element(open.begin(), open.end(), [&graph](int a, int b)
				{
					return graph[a].costSoFar < graph[b].costSoFar;
				});

			open.remove(current);
			graph[current].open = false;

			if (current == nGoal)
			{
				foundGoal = true;
				break;
			}
			graph[current].closed = true;

			for (auto connection : graph[current].conlist)
			{
				int next = connection.nEnd;

				if (graph[next].closed)
					continue;

				float newCost = graph[current].costSoFar + connection.cost;

				if (newCost < graph[next].costSoFar)
				{
					graph[next].costSoFar = newCost;
					graph[next].nConnection = current;

					if (!graph[next].open)
					{
						graph[next].open = true;
						open.push_back(next);
					}
				}
			}
		}

		if (!foundGoal)
			return false;

		int current = nGoal;

		while (current != nStart)
		{
			path.push_back(current);
			current = graph[current].nConnection;
		}

		path.push_back(nStart);
		reverse(path.begin(), path.end());

		return true;

}


#pragma warning (disable: 4244)
float Coords[][2] = {
	{ 352, 110 },
	{ 544, 220 },
	{ 608, 288 },
	{ 608, 96 },
	{ 992, 288 },
	{ 1056, 96 },
	{ 992, 160 },
	{ 1184, 160 },
	{ 992, 480 },
	{ 1184, 480 },
	{ 1184, 672 },
	{ 800, 672 },
	{ 736, 416 },
	{ 544, 416 },
	{ 512, 672 },
	{ 96, 672 },
	{ 96, 416 },
	{ 352, 416 },
};

int Connections[][2] = {
	{ 0, 17 },
	{ 1, 2 },
	{ 1, 3 },
	{ 2, 3 },
	{ 2, 4 },
	{ 4, 6 },
	{ 5, 7 },
	{ 6, 7 },
	{ 7, 9 },
	{ 8, 9 },
	{8, 12 },
	{ 9, 10 },
	{ 10, 11 },
	{ 11, 14 },
	{ 12, 13 },
	{ 13, 17 },
	{ 14, 15 },
	{ 15, 16 },
};

char* CMyGame::m_tileLayout[12] =
{
	"XXXXXXX  XXXXXXXX  X",
	"X     X   X   XX   X",
	"X  X  XX  X   X    X" ,
	"X XX            XX X",
	"X               X  X",
	"X  XX  XXXXXXXXXXX X",
	"X  XX              X",
	"X    XXXXXXXX      X",
	"X    X      X  XX  X",
	"X    X  XX  X  XX  X",
	"X                  X",
	"XXXXXXXXXXXXXXXXXXXX",
};
bool LineBlockedByWall(CVector start, CVector end, char* tileLayout[12])
{
	for (int y = 0; y < 12; y++)
	{
		for (int x = 0; x < 20; x++)
		{
			if (tileLayout[y][x] == 'X')
			{
				float left = x * 64.0f;
				float right = left + 64.0f;
				float bottom = y * 64.0f;
				float top = bottom + 64.0f;

				CVector p1(left, bottom);
				CVector p2(right, bottom);
				CVector p3(right, top);
				CVector p4(left, top);

				if (Intersection(start, end, p1, p2) || Intersection(start, end, p2, p3) || Intersection(start, end, p3, p4) || Intersection(start, end, p4, p1))
				{
					return true;
				}
			}
		}
	}

	return false;
}

CMyGame::CMyGame(void) :
	m_ross(544, 96, 64, 64, 0),
	m_guard(992, 288, 64, 64, 0),
	m_guard2(350, 680, 64, 64, 0),
	m_keyCard(580, 540, "KeyCard.png", CColor::White(), 0),
	m_exit(1150,35, "exit.png", CColor::White(), 0),
	m_gameOverScreen(640, 384, "gameOver.png", CColor::White(), 0),
	m_winScreen(640, 384, "WinScreen.png", CColor::White(), 0),
	m_background(640, 384, "Area51Background.png", CColor::White(), 0)
{
	m_up = false;
	m_down = false;
	m_left = false;
	m_right = false;

	m_ross.LoadAnimation("Ross.png", "walkRight", CSprite::Sheet(4, 2).Row(1).From(0).To(1));
	m_ross.LoadAnimation("Ross.png", "walkLeft", CSprite::Sheet(4, 2).Row(1).From(2).To(3));
	m_ross.LoadAnimation("Ross.png", "idle", CSprite::Sheet(4, 2).Row(0).From(0).To(1));
	m_ross.LoadAnimation("Ross.png", "walkUp", CSprite::Sheet(4, 2).Row(0).From(2).To(2));
	m_ross.LoadAnimation("Ross.png", "walkDown", CSprite::Sheet(4, 2).Row(0).From(3).To(3));

	m_guard.LoadAnimation("securityGuard.png", "guardRight", CSprite::Sheet(4, 2).Row(1).From(0).To(1));
	m_guard.LoadAnimation("securityGuard.png", "guardLeft", CSprite::Sheet(4, 2).Row(1).From(2).To(3));
	m_guard.LoadAnimation("securityGuard.png", "guardIdle", CSprite::Sheet(4, 2).Row(0).From(0).To(1));
	m_guard.LoadAnimation("securityGuard.png", "guardUp", CSprite::Sheet(4, 2).Row(0).From(2).To(2));
	m_guard.LoadAnimation("securityGuard.png", "guardDown", CSprite::Sheet(4, 2).Row(0).From(3).To(3));

	m_guard2.LoadAnimation("securityGuard.png", "guard2Right", CSprite::Sheet(4, 2).Row(1).From(0).To(1));
	m_guard2.LoadAnimation("securityGuard.png", "guard2Left", CSprite::Sheet(4, 2).Row(1).From(2).To(3));
	m_guard2.LoadAnimation("securityGuard.png", "guard2Idle", CSprite::Sheet(4, 2).Row(0).From(0).To(1));
	m_guard2.LoadAnimation("securityGuard.png", "guard2Up", CSprite::Sheet(4, 2).Row(0).From(2).To(2));
	m_guard2.LoadAnimation("securityGuard.png", "guard2Down", CSprite::Sheet(4, 2).Row(0).From(3).To(3));

	m_guard2.SetAnimation("guard2Idle", 4);
	m_guard.SetAnimation("guardIdle", 4);
	m_ross.SetAnimation("idle", 4);

	// create graph structure - nodes
	for (float* coord : Coords)
		m_graph.push_back(NODE{ CVector(coord[0], coord[1]) });

	// create graph structure - connections
	for (int* conn : Connections)
	{
		int ind1 = conn[0];
		int ind2 = conn[1];

		NODE& node1 = m_graph[ind1];
		NODE& node2 = m_graph[ind2];

		if (LineBlockedByWall(node1.pos, node2.pos, m_tileLayout))
			continue;

		float dist = Distance(node1.pos, node2.pos);

		node1.conlist.push_back(CONNECTION{ ind2, dist });
		node2.conlist.push_back(CONNECTION{ ind1, dist });
	}

	


}

CMyGame::~CMyGame(void)
{
}

int FindNearestNode(vector<NODE>& graph, CVector position)
{
	int nearestNode = -1;
	float shortestDistance = FLT_MAX;

	for (int i = 0; i < graph.size(); i++)
	{
		float distance = (graph[i].pos - position).Length();

		if (distance < shortestDistance)
		{
			shortestDistance = distance;
			nearestNode = i;
		}
	}
	return nearestNode;
}

bool CreateGuardPath(vector<NODE>& graph, CVector guardPosition, CVector targetPosition, list<CVector>& waypoints)
{
	waypoints.clear();

	int startNode = FindNearestNode(graph, guardPosition);
	int goalNode = FindNearestNode(graph, targetPosition);

	vector<int> path;

	if (startNode == -1 || goalNode == -1)
		return false;

	if (!PathFind(graph, startNode, goalNode, path))
		return false;


for (int i = 1; i < path.size(); i++)
{
	waypoints.push_back(graph[path[i]].pos);
}

waypoints.push_back(targetPosition);

return true;

}


/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	Uint32 t = GetTime();

	float dx = 0;
	float dy = 0;

	if (m_up) dy += 1;
	if (m_down) dy -= 1;
	if (m_left) dx -= 1;
	if (m_right) dx += 1;

	if (dx != 0 && dy != 0)
	{
		dx *= 0.7071f;
		dy *= 0.7071f;
	}

	//ross movement 
	m_ross.SetVelocity(dx * 200, dy * 200);

	if (dx > 0)
	{
		if (m_currentAnimation != 1)
		{
			m_ross.SetAnimation("walkRight", 8);
			m_currentAnimation = 1;
		}
	}
	else if (dx < 0)
	{
		if (m_currentAnimation != 2)
		{
			m_ross.SetAnimation("walkLeft", 8);
			m_currentAnimation = 2;
		}
	}
	else if (dy > 0)
	{
		if (m_currentAnimation != 3)
		{
			m_ross.SetAnimation("walkUp", 4);
			m_currentAnimation = 3;
		}
	}
	else if (dy < 0)
	{
		if (m_currentAnimation != 4)
		{
			m_ross.SetAnimation("walkDown", 4);
			m_currentAnimation = 4;
		}
	}
	else
	{
		if (m_currentAnimation != 0)
		{
			m_ross.SetAnimation("idle", 4);
			m_currentAnimation = 0;
		}
	}

	CVector oldPosition = m_ross.GetPosition();

	//ross update
	m_ross.Update(t);

	//ross wall detection
	CVector newPosition = m_ross.GetPosition();

	float x = newPosition.GetX();
	float y = newPosition.GetY();

	int tileX = (int)(x / 64);
	int tileY = (int)(y / 64);

	if (x < 0 || x >= 1280 || y < 0 || y >= 768 || m_tileLayout[tileY][tileX] != ' ')
	{
		m_ross.SetPosition(oldPosition);
	}

	//check if KeyCard collected by ross
	if (!m_keyCardCollected && (m_ross.GetPosition() - m_keyCard.GetPosition()).Length() < 40.0f)
	{
		m_keyCardCollected = true;
	}
	//if ross has keycard and makes it to the exit, gameOver.
	if ((m_ross.GetPosition() - m_exit.GetPosition()).Length() < 50.0f)
	{
		if (m_keyCardCollected)
		{
			m_gameOver = false;
			m_winScreenActive = true;
		}
	}


	//ross is within range of guard check
	float detectionRange = 250.0f;
	float catchDistance = 40.0f;

	CVector distanceToRoss = m_ross.GetPosition() - m_guard.GetPosition();

	// guard can only spot ross when he's in front of him NOT behind (visability cone)
	CVector guardDirection = Normalise(m_guard.GetVelocity());
	CVector rossDirection = Normalise(distanceToRoss);

	bool wallBlocked = false;

	if (distanceToRoss.Length() <= detectionRange && Dot(rossDirection, guardDirection) > 0.5f)
	{
		CVector guardPos = m_guard.GetPosition();
		CVector rossPos = m_ross.GetPosition();

		for (int y = 0; y < 12; y++)
		{
			for (int x = 0; x < 20; x++)
			{
				if (m_tileLayout[y][x] == 'X')
				{
					float left = x * 64.0f;
					float right = left + 64.0f;
					float bottom = y * 64.0f;
					float top = bottom + 64.0f;

					CVector p1(left, bottom);
					CVector p2(right, bottom);
					CVector p3(right, top);
					CVector p4(left, top);

					if (Intersection(guardPos, rossPos, p1, p2) || Intersection(guardPos, rossPos, p2, p3) || Intersection(guardPos, rossPos, p3, p4) || Intersection(guardPos, rossPos, p4, p1))
					{
						wallBlocked = true;
					}
				}
			}
		}
	}
	//detction check
	bool rossInGuardZone = m_ross.GetPosition().GetY() <= 350.0f;

	if (rossInGuardZone && distanceToRoss.Length() <= detectionRange && Dot(rossDirection, guardDirection) > 0.5f && !wallBlocked)
	{
		m_guardCanSeeRoss = true;
		m_guardHasSpottedRoss = true;
		m_guardLastKnownPosition = m_ross.GetPosition();
	}
	else
	{
		m_guardCanSeeRoss = false;
	}

	if (!rossInGuardZone && m_guardHasSpottedRoss)
	{
		m_guardReturnToPatrol = true;
	}

	// guard 2 detection code

	float guard2DetectionRange = 250.0f;

	CVector distanceToRoss2 = m_ross.GetPosition() - m_guard2.GetPosition();

	// guard can only spot ross when he's in front of him NOT behind (visability cone)
	CVector guard2Direction = Normalise(m_guard2.GetVelocity());
	CVector rossDirection2 = Normalise(distanceToRoss2);

	bool guard2wallBlocked = false;

	if (distanceToRoss2.Length() <= guard2DetectionRange && Dot(rossDirection2, guard2Direction) > 0.5f)
	{
		CVector guard2Pos = m_guard2.GetPosition();
		CVector rossPos = m_ross.GetPosition();

		for (int y = 0; y < 12; y++)
		{
			for (int x = 0; x < 20; x++)
			{
				if (m_tileLayout[y][x] == 'X')
				{
					float left = x * 64;
					float right = left + 64;
					float bottom = y * 64;
					float top = bottom + 64;

					CVector p1(left, bottom);
					CVector p2(right, bottom);
					CVector p3(right, top);
					CVector p4(left, top);

					if (Intersection(guard2Pos, rossPos, p1, p2) || Intersection(guard2Pos, rossPos, p2, p3) || Intersection(guard2Pos, rossPos, p3, p4) || Intersection(guard2Pos, rossPos, p4, p1))
					{
						guard2wallBlocked = true;
					}
				}
			}
		}
	}
	// guard 2 detction check
	bool rossInGuard2Zone = m_ross.GetPosition().GetY() > 350.0f;

	if (!rossInGuard2Zone && m_guard2HasSpottedRoss)
	{
		m_guard2ReturnToPatrol = true;
	}

	if (rossInGuard2Zone && distanceToRoss2.Length() <= guard2DetectionRange && Dot(rossDirection2, guard2Direction) > 0.5f && !guard2wallBlocked)
	{
		m_guard2CanSeeRoss = true;
		m_guard2HasSpottedRoss = true;
		m_guard2LastKnownPosition = m_ross.GetPosition();
	}
	else
	{
		m_guard2CanSeeRoss = false;
	}

	//guard seek movement 
	if (!m_guardHasSpottedRoss)
	{
		if (m_guardMovingDown)
		{
			m_guard.SetVelocity(0, -100);
			if (m_guardCurrentAnimation != 1)
			{
				m_guard.SetAnimation("guardDown", 4);
				m_guardCurrentAnimation = 1;
			}
		}
		else
		{
			m_guard.SetVelocity(0, 100);
			if (m_guardCurrentAnimation != 2)
			{
				m_guard.SetAnimation("guardUp", 4);
				m_guardCurrentAnimation = 2;
			}
		}

		CVector guardPosition = m_guard.GetPosition();

		if (guardPosition.GetY() <= 140)
		{
			m_guard.SetPosition(CVector(992, 140));
			m_guardMovingDown = false;
		}
		else if (guardPosition.GetY() >= 288)
		{
			m_guard.SetPosition(CVector(992, 288));
			m_guardMovingDown = true;
		}
	}
	else
	{
		//return desitination for patrol guard
		CVector targetPosition;

		if (m_guardReturnToPatrol)
		{
			targetPosition = CVector(992, 288);
		}
		else if (m_guardCanSeeRoss)
		{
			targetPosition = m_ross.GetPosition();
		}
		else
		{
			targetPosition = m_guardLastKnownPosition;
		}

		CVector direction = Normalise(targetPosition - m_guard.GetPosition());

		m_guard.SetVelocity(direction.GetX() * 140, direction.GetY() * 140);

		if (direction.Length() > 0)
		{
			if (fabs(direction.GetX()) > fabs(direction.GetY()))
			{
				if (direction.GetX() > 0)
				{
					if (m_guardCurrentAnimation != 3)
					{
						m_guard.SetAnimation("guardRight", 4);
						m_guardCurrentAnimation = 3;
					}
				}
				else
				{
					if (m_guardCurrentAnimation != 4)
					{
						m_guard.SetAnimation("guardLeft", 4);
						m_guardCurrentAnimation = 4;
					}
				}
			}
			else if (direction.GetY() > 0)
			{
				if (m_guardCurrentAnimation != 2)
				{
					m_guard.SetAnimation("guardUp", 4);
					m_guardCurrentAnimation = 2;
				}
			}
			else
			{
				if (m_guardCurrentAnimation != 1)
				{
					m_guard.SetAnimation("guardDown", 4);
					m_guardCurrentAnimation = 1;
				}
			}
		}
		else
		{
			m_guard.SetVelocity(0, 0);
			m_guard.SetAnimation("guardIdle", 4);
			m_guardCurrentAnimation = 0;
		}
	}

	CVector oldGuardPosition = m_guard.GetPosition();

	//guard2 patrolling / chase movement

	if (!m_guard2HasSpottedRoss)
	{
		if (m_guard2MovingRight)
		{
			m_guard2.SetVelocity(100, 0);
			if (m_guard2CurrentAnimation != 0)
			{
				m_guard2.SetAnimation("guard2Right", 8);
				m_guard2CurrentAnimation = 0;
			}
			if (m_guard2.GetPosition().GetX() >= 800)
			{
				m_guard2MovingRight = false;
			}
		}
		else
		{
			m_guard2.SetVelocity(-100, 0);

			if (m_guard2CurrentAnimation != 1)
			{
				m_guard2.SetAnimation("guard2Left", 8);
				m_guard2CurrentAnimation = 1;
			}
			if (m_guard2.GetPosition().GetX() <= 350)
			{
				m_guard2MovingRight = true;
			}
		}
	}
	else
	{
		CVector targetPosition;

		if (m_guard2ReturnToPatrol)
		{
			targetPosition = CVector(350, 680);
		}
		else if (m_guard2CanSeeRoss)
		{
			targetPosition = m_ross.GetPosition();
		}
		else
		{
			targetPosition = m_guard2LastKnownPosition;
		}

		CVector distanceToTarget = targetPosition - m_guard2.GetPosition();

		if (distanceToTarget.Length() > 20.0f)
		{
			CVector direction = Normalise(distanceToTarget);
			m_guard2.SetVelocity(direction.GetX() * 140, direction.GetY() * 140);

			if (fabs(direction.GetX()) > fabs(direction.GetY()))
			{
				if (direction.GetX() > 0)
				{
					if (m_guard2CurrentAnimation != 0)
					{
						m_guard2.SetAnimation("guard2Right", 8);
						m_guard2CurrentAnimation = 0;
					}
				}
				else
				{
					if (m_guard2CurrentAnimation != 1)
					{
						m_guard2.SetAnimation("guard2Left", 8);
						m_guard2CurrentAnimation = 1;
					}
				}
			}
		}
		else
		{
			m_guard2.SetVelocity(0, 0);

			if (m_guard2CurrentAnimation != 2)
			{
				m_guard2.SetAnimation("guard2Idle", 4);
				m_guard2CurrentAnimation = 2;
			}
		}
	}
		/*
			else if (direction.GetY() > 0)
			{
				if (m_guardCurrentAnimation != 2)
				{
					m_guard.SetAnimation("guardUp", 4);
					m_guardCurrentAnimation = 2;
				}
			}
			else
			{
				if (m_guardCurrentAnimation != 1)
				{
					m_guard.SetAnimation("guardDown", 4);
					m_guardCurrentAnimation = 1;
				}
			}
		}
		*/

		CVector oldGuard2Position = m_guard2.GetPosition();

	m_guard.Update(t);
	m_guard2.Update(t);
	m_exit.Update(t);

	//guard 2 return to patrol / wall detection

	CVector newGuard2Position = m_guard2.GetPosition();

	float guard2X = newGuard2Position.GetX();
	float guard2Y = newGuard2Position.GetY();

	int guard2TileX = (int)(guard2X / 64);
	int guard2TileY = (int)(guard2Y / 64);

	if (guard2X < 0 || guard2X >= 1280 || guard2Y < 0 || guard2Y >= 768 || m_tileLayout[guard2TileY][guard2TileX] != ' ')
	{
		m_guard2.SetPosition(CVector(newGuard2Position.GetX(), oldGuard2Position.GetY()));

		guard2X = m_guard2.GetPosition().GetX();
		guard2Y = m_guard2.GetPosition().GetY();

		guard2TileX = (int)(guard2X / 64);
		guard2TileY = (int)(guard2Y / 64);

		if (guard2X < 0 || guard2X >= 1280 || guard2Y < 0 || guard2Y >= 768 || m_tileLayout[guard2TileY][guard2TileX] != ' ')
		{
			m_guard2.SetPosition(CVector(oldGuard2Position.GetX(), newGuard2Position.GetY()));

			guard2X = m_guard2.GetPosition().GetX();
			guard2Y = m_guard2.GetPosition().GetY();

guard2TileX = (int)(guard2X / 64);
guard2TileY = (int)(guard2Y / 64);

if (guard2X < 0 || guard2X >= 1280 || guard2Y < 0 || guard2Y >= 768 || m_tileLayout[guard2TileY][guard2TileX] != ' ')
{
	m_guard2.SetPosition(oldGuard2Position);
}
		}
	}


	if (!m_guard2CanSeeRoss && !m_guard2ReturnToPatrol && (m_guard2.GetPosition() - m_guard2LastKnownPosition).Length() <= 20.0f)
	{
		m_guard2ReturnToPatrol = true;;

	}
	if (m_guard2ReturnToPatrol && (m_guard2.GetPosition() - CVector(350, 680)).Length() <= 20.0f)
	{
		m_guard2ReturnToPatrol = false;
		m_guard2HasSpottedRoss = false;
		m_guard2CanSeeRoss = false;
		m_guard2LastKnownPosition = CVector(0, 0);
		m_guard2MovingRight = true;
	}

	//gameover if guard 2 reaches ross
	if ((m_guard2.GetPosition() - m_ross.GetPosition()).Length() <= catchDistance)
	{
		m_gameOver = true;
	}

	// guard 1 wall detection 
	CVector newGuardPosition = m_guard.GetPosition();

	float guardX = newGuardPosition.GetX();
	float guardY = newGuardPosition.GetY();

	int guardTileX = (int)(guardX / 64);
	int guardTileY = (int)(guardY / 64);

	if (guardX < 0 || guardX >= 1280 || guardY < 0 || guardY >= 768 || m_tileLayout[guardTileY][guardTileX] != ' ')
	{
		m_guard.SetPosition(CVector(newGuardPosition.GetX(), oldGuardPosition.GetY()));

		guardX = m_guard.GetPosition().GetX();
		guardY = m_guard.GetPosition().GetY();

		guardTileX = (int)(guardX / 64);
		guardTileY = (int)(guardY / 64);

		if (guardX < 0 || guardX >= 1280 || guardY < 0 || guardY >= 768 || m_tileLayout[guardTileY][guardTileX] != ' ')
		{
			m_guard.SetPosition(CVector(oldGuardPosition.GetX(), newPosition.GetY()));

			guardX = m_guard.GetPosition().GetX();
			guardY = m_guard.GetPosition().GetY();

			guardTileX = (int)(guardX / 64);
			guardTileY = (int)(guardY / 64);

			if (guardX < 0 || guardX >= 1280 || guardY < 0 || guardY >= 768 || m_tileLayout[guardTileY][guardTileX] != ' ')
			{
				m_guard.SetPosition(oldGuardPosition);
			}
		}
	}


	//guard return to patrol point if looses sight of ross
	if (!m_guardCanSeeRoss && !m_guardReturnToPatrol && (m_guard.GetPosition() - m_guardLastKnownPosition).Length() <= 20.0f)
	{
		m_guardReturnToPatrol = true;;

	}
	if (m_guardReturnToPatrol && (m_guard.GetPosition() - CVector(992, 288)).Length() <= 15.0f)
	{
		m_guardReturnToPatrol = false;
		m_guardHasSpottedRoss = false;
		m_guardCanSeeRoss = false;
		m_guardLastKnownPosition = CVector(0, 0);
		m_guardMovingDown = true;
		m_guard.SetVelocity(0, -100);
	}

	//gameover if guard reaches ross
	if ((m_guard.GetPosition() - m_ross.GetPosition()).Length() <= catchDistance)
	{
		m_gameOver = true;
	}
}

void CMyGame::OnDraw(CGraphics* g)
{
	if (m_gameOver)
	{
		m_gameOverScreen.Draw(g);
		return;
	}
	if (m_winScreenActive)
	{
		m_winScreen.Draw(g);
		return;
	}

	m_background.Draw(g);
	m_tiles.for_each(&CSprite::Draw, g);
	/*
	for (NODE n : m_graph)
		for (CONNECTION c : n.conlist)
			g->DrawLine(n.pos, m_graph[c.nEnd].pos, CColor::Red());
	
	m_nodes.for_each(&CSprite::Draw, g);
	*/

	if (!m_keyCardCollected)
	{
		m_keyCard.Draw(g);
	}
	
	m_exit.Draw(g);
	m_ross.Draw(g);
	m_guard.Draw(g);
	m_guard2.Draw(g);
	
	/*
	CVector previous = m_guard.GetPosition();

	for (CVector waypoint : m_guardWaypoints)
	{
		g->DrawLine(previous, waypoint, CColor::Red());
		previous = waypoint;
	}
	*/
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	// Create Nodes

	int i = 0;
	for (NODE n : m_graph)
	{
		stringstream s;
		s << i++;
		m_nodes.push_back(new CSpriteOval(n.pos, 12, CColor::White(), CColor::Black(), 0));
		m_nodes.push_back(new CSpriteText(n.pos, "arial.ttf", 14, s.str(), CColor::Black(), 0));
	}

	// Create Tiles
	for (int y = 0; y < 12; y++)
		for (int x = 0; x < 20; x++)
		{
			if (m_tileLayout[y][x] == ' ')
				continue;

			int nTile = 5;
			if (y > 0 && m_tileLayout[y - 1][x] == ' ') nTile -= 3;
			if (y < 11 && m_tileLayout[y + 1][x] == ' ') nTile += 3;
			if (x > 0 && m_tileLayout[y][x - 1] == ' ') nTile--;
			if (x < 20 && m_tileLayout[y][x + 1] == ' ') nTile++;
			if (nTile == 5 && x > 0 && y > 0 && m_tileLayout[y - 1][x - 1] == ' ') nTile = 14;
			if (nTile == 5 && x < 20 && y > 0 && m_tileLayout[y - 1][x + 1] == ' ') nTile = 13;
			if (nTile == 5 && x > 0 && y < 11 && m_tileLayout[y + 1][x - 1] == ' ') nTile = 11;
			if (nTile == 5 && x < 20 && y < 11 && m_tileLayout[y + 1][x + 1] == ' ') nTile = 10;
			
			nTile--;
			m_tiles.push_back(new CSprite(x * 64.f + 32.f, y * 64.f + 32.f, new CGraphics("MyTiles.png", 3, 5, nTile % 3, nTile / 3), 0));
		}
}

// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{
	StartGame();	// exits the menu mode and starts the game mode
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{
	m_gameOver = false;
	m_keyCardCollected = false;

	m_ross.SetPosition(CVector(544, 96));
	m_ross.SetVelocity(0, 0);

	m_guard.SetPosition(CVector(992, 288));
	m_guard.SetVelocity(0, 0);
	m_guardHasSpottedRoss = false;
	m_guardCanSeeRoss = false;
	m_guardReturnToPatrol = false;
	m_guardLastKnownPosition = CVector(0, 0);
	m_guardMovingDown = true;

	m_guard2.SetPosition(CVector(350, 680));
	m_guard2.SetVelocity(0, 0);
	m_guard2HasSpottedRoss = false;
	m_guard2CanSeeRoss = false;
	m_guard2ReturnToPatrol = false;
	m_guard2LastKnownPosition = CVector(0, 0);
	m_guard2MovingRight = true;

	m_currentAnimation = -1;
	m_ross.SetAnimation("Idle", 4);
	m_guard.SetAnimation("guardIdle", 4);
	m_guard2.SetAnimation("guard2Idle", 4);

	m_up = false;
	m_down = false;
	m_left = false;
	m_right = false;
}

// called when a new level started - first call for nLevel = 1
void CMyGame::OnStartLevel(Sint16 nLevel)
{
}

// called when the game is over
void CMyGame::OnGameOver()
{
}

// one time termination code
void CMyGame::OnTerminate()
{
}

/////////////////////////////////////////////////////
// Keyboard Event Handlers

void CMyGame::OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode)
{
	if (sym == SDLK_F4 && (mod & (KMOD_LALT | KMOD_RALT)))
		StopGame();

	if (sym == SDLK_SPACE)
	{
		if (m_gameOver || m_winScreenActive)
		{
			m_gameOver = false;
			m_winScreenActive = false;
			NewGame();
		}
		else
		{
			PauseGame();
		}
	}
	if (sym == SDLK_F2)
		NewGame();

	

	if (sym == SDLK_UP) m_up = true;
	if (sym == SDLK_DOWN) m_down = true;
	if (sym == SDLK_LEFT) m_left = true; 
	if (sym == SDLK_RIGHT) m_right = true;
	
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
	if (sym == SDLK_UP)m_up = false;
	if (sym == SDLK_DOWN)m_down = false;
	if (sym == SDLK_LEFT)m_left = false;
	if (sym == SDLK_RIGHT)m_right = false;
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{
}

void CMyGame::OnLButtonDown(Uint16 x, Uint16 y)
{
	
}

void CMyGame::OnLButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonUp(Uint16 x,Uint16 y)
{
}

bool Intersection(CVector a, CVector b, CVector c, CVector d, float &k1, float &k2)
{
	CVector v1 = b - a;
	CVector v2 = d - c;
	CVector con = c - a;

	float det = v1.m_x * v2.m_y - v1.m_y * v2.m_x;

	if (det != 0)
	{
		k1 = (v2.m_y * con.m_x - v2.m_x * con.m_y) / det;
		k2 = (v1.m_y * con.m_x - v1.m_x * con.m_y) / det;
		return true;
	}
	else
	{
		return false;
	}
}
bool Intersection(CVector a, CVector b, CVector c, CVector d)
{
	float k1, k2;

	if (!Intersection(a, b, c, d, k1, k2))
		return false;
	return k1 >= 0 && k1 <= 1.f && k2 >= 0 && k2 <= 1.f;
}
