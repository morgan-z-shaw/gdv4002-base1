#include "Engine.h"
#include <math.h>

// Function prototypes
void myUpdate(GLFWwindow* window, double tDelta);
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);
// Global Variables
bool bPressed = false;
bool dPressed = false;
bool sPressed = false;
bool aPressed = false;
bool wPressed = false;
bool vPressed = false;
bool uPressed = false;
bool rPressed = false;
int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024, 10.0f);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	//
	// Setup game scene objects here
	//
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthFunc(GL_ALWAYS);

	
	addObject("player", glm::vec2(0.0f, 0.0f), glm::radians(0.0f), glm::vec2(0.4f, 0.4f), "Resources\\textures\\player1_ship.png");
	
	addObject("enemy_danger", glm::vec2(2.0f, 2.0f), glm::radians(0.0f), glm::vec2(1.5f, 1.5f), "Resources\\textures\\black_hole.png");

	addObject("enemy_basic", glm::vec2(3.0f, 3.0f), glm::radians(0.0f), glm::vec2(0.4f, 0.4f), "Resources\\textures\\asteroid_small.png");

	addObject("enemy_large", glm::vec2(1.0f, .0f), glm::radians(0.0f), glm::vec2(0.8f, 0.8f), "Resources\\textures\\asteroid_large.png");


	addObject("enemy_planet", glm::vec2(-1.0f, -1.0f), glm::radians(0.0f), glm::vec2(1.0f, 1.0f), "Resources\\textures\\rare_enemy_planet.png");
	
	
	setUpdateFunction(myUpdate);
	setKeyboardHandler(myKeyboardHandler); 
		const float pi = 3.141593f;
	// addObject("test", glm::vec2(1.0f, 1.0f), 45.0f * pi / 180.0f);
	

	//
	// Set callback functions
	//
	

	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}
bool fpEqual(float x, float y, float diff = 0.000001f) {

	float absDifference = fabs(x - y);
	if (absDifference < diff)
		return true;
	else
		return false;
} 


void myUpdate(GLFWwindow* window, double tDelta) {
	const float pi = 3.141593f;
	static glm::vec2 playerVelocity = glm::vec2(0.0f, 0.0f);
	static float playerMass = 1.0f;
	const float thrust = 2.0f;
		static glm::vec2 enemy_planetVelocity = glm::vec2(0.0f, 0.0f);
		static float enemy_planetMass = 1.0f;
		
		GameObject2D* enemy_planet = getObject("enemy_planet");
		if (enemy_planet != nullptr) {
			glm::vec2 f = glm::vec2(0.0f, 0.0f);

			f += glm::vec2(0.0f, -1.0f);
			glm::vec2 a = f / enemy_planetMass;
			enemy_planetVelocity = enemy_planetVelocity + a * (float)tDelta;
			enemy_planet->position = enemy_planet->position + enemy_planetVelocity * (float)tDelta;
		}

	GameObject2D* player = getObject("player");
	if (player != nullptr) {

		if (uPressed) {
			playerVelocity.x = 0.0f;
			playerVelocity.y = 0.0f;
			player->position.y += 1.0f * (float)tDelta;
		
		}
		if (dPressed) {
			playerVelocity.x = 0.0f;
				playerVelocity.y = -0.5f;
				player->position.x += 1.0f * (float)tDelta;
				if (fpEqual(glm::degrees(player->orientation), 180.0f, 10.0f)) {

					player->orientation += -90.0f * (pi / 180.0f) * (float)tDelta;
				}
				else {
					player->orientation += -90.0f * (pi / 180.0f) * (float)tDelta;
				}
		}
		if (aPressed) {
			playerVelocity.x = 0.0f;
			playerVelocity.y = -0.5f;
			player->position.x -= 1.0f * (float)tDelta;
			if (fpEqual(glm::degrees(player->orientation), 90.0f, 10.0f)) {

				player->orientation += 90.0f * (pi / 180.0f) * (float)tDelta;
			}
			else {
				player->orientation += 90.0f * (pi / 180.0f) * (float)tDelta;
			}
		}
			if (wPressed) {
				//playerVelocity.x = 0.0f;
				playerVelocity.y = 0.0f;
				///player->position.x -= 1.0f * (float)tDelta;
				struct Vec2 { float x, y; };
				Vec2 position{ 2.0f, 1.0f };

				float vx = cosf(player->orientation);
				float vy = sinf(player->orientation);

				Vec2 playerVelocity{ vx, vy }; // units per second
			
				player->position.x += playerVelocity.x * tDelta;
				player->position.y += playerVelocity.y * tDelta;
	


				}
		
		

		if (sPressed) {
			playerVelocity.x = 0.0f;
			playerVelocity.y = 0.0f;
			player->position.y -= 1.0f * (float)tDelta;
			
			
		}
		if (vPressed) {
			playerVelocity.x = 0.0f;
			playerVelocity.y = 0.0f;
		}
		else {

			
			glm::vec2 f = glm::vec2(0.0f, 0.0f);

			f += glm::vec2(0.0f, -1.0f);


			glm::vec2(0.0f, -1.0f);
			if (bPressed) {
				f += glm::vec2(0.0f, 2.0f);
			}
			if (rPressed) {
			
					}
			

			// 1. accumulate forces
			glm::vec2 a = f / playerMass;
			playerVelocity = playerVelocity + a * (float)tDelta;
			player->position = player->position + playerVelocity * (float)tDelta;
		}


		if (player->position.y < -6.0f) {
			player->position.y = 5.5f;
		}
		if (player->position.y > 6.0f) {
			player->position.y = -5.5f;
		}
		if (player->position.x > 6.0f) {
			player->position.x = -5.5f;
		}
		if (player->position.x < -6.0f) {
			player->position.x = 5.5f;
		}

		if (glm::degrees(player->orientation) >= 360.0f) {
			player->orientation -= 2.0f * pi;
		}

		if (glm::degrees(player->orientation) <= -360.0f) {
			player->orientation += 2.0f * pi;
		}
	}
}
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods) //NEW START
{
	// Check if the key was just pressed
	if (action == GLFW_PRESS) {

		// now check which key was pressed...
		switch (key)
		{
		case GLFW_KEY_ESCAPE:
			// If escape is pressed tell GLFW we want to close the window(and quit)
			glfwSetWindowShouldClose(window, true);
			break;
		case GLFW_KEY_B:
			bPressed = true;
			break;
		case GLFW_KEY_W:
			wPressed = true;
			break;
		case GLFW_KEY_S:
			sPressed = true;
			break;
		case GLFW_KEY_D:
			dPressed = true;
			break;
		case GLFW_KEY_A:
			aPressed = true;
			break;
		case GLFW_KEY_V:
			vPressed = true;
			break;
		case GLFW_KEY_U:
			uPressed = true;
			break;
		case GLFW_KEY_R:
			rPressed = true;
			break;
		}
	}
	// If not pressed, check the key has just been released
	else if (action == GLFW_RELEASE) {
		switch (key)
		{
		case GLFW_KEY_ESCAPE:
			// If escape is pressed tell GLFW we want to close the window(and quit)
			glfwSetWindowShouldClose(window, true);
			break;
		case GLFW_KEY_B:
			bPressed = false;
			break;
		case GLFW_KEY_W:
			wPressed = false;
			break;
		case GLFW_KEY_S:
			sPressed = false;
			break;
		case GLFW_KEY_D:
			dPressed = false;
			break;
		case GLFW_KEY_A:
			aPressed = false;
			break;
		case GLFW_KEY_O:
			vPressed = false;
			break;
		case GLFW_KEY_U:
			uPressed = false;
			break;
			
		}
	}
}
