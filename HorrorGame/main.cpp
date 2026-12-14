#include "raylib.h"
#include <cmath>
#include <algorithm>
#include <vector>
//C418 rules!
//Author is a son of the terramisu.

struct Player
{
	Vector3 position{0.0f, 0.0f, 0.0f};
	Vector3 position2{position.x, position.y +  1.0f, position.z};
	Vector3 moveDirection = {0.0f, 0.0f, 0.0f};
	float moveLength;
	float frameDistance;
	float speed = 3.5f;
	float runSpeed = 7.0f;
	float currentSpeed = speed;
	float staminaVal;
	float staminaMax = 100.0f;
	float sensitivity = 0.1f;
	float rotationX = 0.0f;
	float rotationY = 0.0f;
	Vector3 direction;
	bool isExhausted = false;
	float R = 0.35f;
	float H = 1.8f;
	
	
	//Player Collision
	BoundingBox GetBounds() const 
    	{
        	return BoundingBox {
            		{ position.x - R, position.y, position.z - R},	//Min
            		{ position.x + R, position.y + H, position.z + R}	//Max
        	}; 
    	}

	
};
struct Pillar
{
	Vector3 position;
	Vector3 size;
	Color color;
	
	//Pillar Collisions
	BoundingBox GetBounds() const 
    	{
        	return BoundingBox {
            	{ position.x - size.x/2, position.y, position.z - size.z/2 },
            	{ position.x + size.x/2, position.y + size.y, position.z + size.z/2 }
        	};
    	}
};
int main()
{
    InitWindow(1280, 720, "Horror Game");
	RenderTexture2D target = LoadRenderTexture(256, 144);
	SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
Player player;
player.staminaVal = 100.0f;
    DisableCursor();

	Camera3D camera = { 0 };

	camera.position = { 3.0f, 2.0f, 0.0f };
	camera.target = { 0.0f, 0.0f, 0.0f };
	Vector2 mouseDelta;
	camera.up = { 0.0f, 1.0f, 0.0f };
	camera.fovy = 90.0f;
	camera.projection = CAMERA_PERSPECTIVE;

std::vector<Pillar> pillars = {
{ {0.0f, 0.0f, 4.0f}, {2.0f, 15.0f, 2.0f}, DARKGRAY }
};
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
	mouseDelta = GetMouseDelta();
	player.rotationX += mouseDelta.x * player.sensitivity;
	player.rotationY -= mouseDelta.y * player.sensitivity;

	player.rotationY = std::clamp(player.rotationY, -89.0f, 89.0f);

	float yaw = player.rotationX * DEG2RAD;
	float pitch = player.rotationY * DEG2RAD;
	Vector3 forward = {cos(yaw), 0.0f, sin(yaw)};
	Vector3 right = {-sin(yaw), 0.0f, cos(yaw)};
	player.direction.x = cos(yaw) * cos(pitch);
	player.direction.y = sin(pitch);
	player.direction.z = sin(yaw) * cos(pitch);
	player.moveDirection = {0.0f, 0.0f, 0.0f};

	//__Movement logic__

	if (IsKeyDown(KEY_W) == true)
	{
	player.moveDirection.x += forward.x;
	player.moveDirection.z += forward.z;
	}
	if (IsKeyDown(KEY_S) == true)
	{
	player.moveDirection.x -= forward.x;
	player.moveDirection.z -= forward.z;
	}

	if (IsKeyDown(KEY_A) == true)
	{
	player.moveDirection.x -= right.x;
	player.moveDirection.z -= right.z;
	}
	if (IsKeyDown(KEY_D) == true)
	{
	player.moveDirection.x += right.x;
	player.moveDirection.z += right.z;
	}

	player.moveLength = std::sqrt(player.moveDirection.x * player.moveDirection.x + player.moveDirection.y * player.moveDirection.y + player.moveDirection.z * player.moveDirection.z);
	if (player.moveLength > 0.0f)
	{
	player.moveDirection.x = player.moveDirection.x / player.moveLength;
	player.moveDirection.y = player.moveDirection.y / player.moveLength;
	player.moveDirection.z = player.moveDirection.z / player.moveLength;
	}

	if (IsKeyDown(KEY_LEFT_SHIFT) == true && player.moveLength > 0 && !player.isExhausted)
	{
	player.currentSpeed = player.runSpeed;
	player.staminaVal -= 15 * GetFrameTime(); 
	}
	else
	{
	player.currentSpeed = player.speed;
	player.staminaVal += 5 * GetFrameTime();
	}
	player.staminaVal = std::clamp(player.staminaVal, 0.0f, player.staminaMax);	
	if (player.staminaVal <= 0)
	{
	player.isExhausted = true;
	}
	else if(player.staminaVal >= 30) 
	{
	player.isExhausted = false;
	}

	float dx = player.moveDirection.x * player.currentSpeed * GetFrameTime();
	float dz = player.moveDirection.z * player.currentSpeed * GetFrameTime();	

	//player.position.y += player.moveDirection.y * player.currentSpeed * GetFrameTime(); - I don't have jumps yet.
	
	BoundingBox playerBox = player.GetBounds();


	float oldX = player.position.x;
	player.position.x += dx;
	for (const auto& pillar : pillars) {
		if (CheckCollisionBoxes(player.GetBounds(), pillar.GetBounds()))
		{
			player.position.x = oldX;
			break;
		}
	}


	float oldZ = player.position.z;
	player.position.z += dz;
	for (const auto& pillar : pillars) {
		if (CheckCollisionBoxes(player.GetBounds(), pillar.GetBounds()))
		{
			player.position.z = oldZ;
			break;
		}
	}

	player.position2 = {
    	player.position.x,
    	player.position.y + 1.0f,
    	player.position.z
	};

	camera.position = {
    	player.position.x,
    	player.position.y + 1.6f,
    	player.position.z
	};

	camera.target = {
    	camera.position.x + player.direction.x,
    	camera.position.y + player.direction.y,
    	camera.position.z + player.direction.z
	};
	BeginTextureMode(target);
	ClearBackground(Color{ 60, 65, 70, 255 });
	BeginMode3D(camera);
	DrawPlane(Vector3 {0.0f, 0.0f, 0.0f},Vector2 {6.0f, 7.0f}, GRAY);  
	DrawCapsule(player.position, player.position2, 0.35f, 10, 5, Color { 112, 31, 126, 255 });
	for (const auto& p : pillars) 
	{
    		DrawCube(
        		Vector3{ p.position.x, p.position.y + p.size.y / 2.0f, p.position.z },
        		p.size.x,
        		p.size.y,
        		p.size.z,
        		p.color
    		);
	}
        EndMode3D(); 
	EndTextureMode();
        BeginDrawing();
	ClearBackground(BLACK);
	DrawTexturePro(target.texture, Rectangle{ 0.0f, 0.0f, (float)target.texture.width, -(float)target.texture.height }, Rectangle{ 0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight() }, Vector2{ 0.0f, 0.0f}, 0.0f, WHITE);
        DrawText("PROTOTYPE 1", 20, 20, 30, GRAY);
        EndDrawing();
    }
	UnloadRenderTexture(target);
    CloseWindow();

    return 0;
}
