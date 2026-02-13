#include <string>
#include <vector>

#include "raylib.h"

#define SCR_WIDTH 1280
#define SCR_HEIGHT 800
#define SCR_PADDING 15

#define PLYR_HEIGHT 150
#define PLYR_WIDTH 10
#define PLYR_VELOCITY 8.0f

#define BALL_RADIUS 8
#define BALL_VELOCITY 10.0f

#define UI_SCORE_SIZE 64

using namespace std;

typedef struct {
	Vector2 pos_p1 = {
		SCR_PADDING,
		(SCR_HEIGHT - PLYR_HEIGHT)/2,
	};

	Vector2 pos_p2 = {
		SCR_WIDTH-PLYR_WIDTH-SCR_PADDING,
		(SCR_HEIGHT - PLYR_HEIGHT)/2,
	};

	Vector2 pos_ball = {
		(SCR_WIDTH - BALL_RADIUS)/2,
		(SCR_HEIGHT - BALL_RADIUS)/2,
	};

	Vector2 ball_direction = {1.0f, 1.0f};

	int score_p1 = 0;
	int score_p2 = 0;

	bool auto_p2 = true;
} GameState;

void draw_entities(GameState *gs){
		Rectangle p1 = {
			gs->pos_p1.x,
			gs->pos_p1.y,
			PLYR_WIDTH,
			PLYR_HEIGHT,
		};

		Rectangle p2 = {
			gs->pos_p2.x,
			gs->pos_p2.y,
			PLYR_WIDTH,
			PLYR_HEIGHT,
		};

		DrawRectangleRec(p1, WHITE);
		DrawRectangleRec(p2, WHITE);
		DrawCircle(gs->pos_ball.x, gs->pos_ball.y, BALL_RADIUS, WHITE);
}

void draw_arena(){
	DrawLineDashed((Vector2){SCR_WIDTH/2, SCR_PADDING+10}, (Vector2){SCR_WIDTH/2, SCR_HEIGHT}, 10, 10, {255,255,255,80});
	DrawCircleLines(SCR_WIDTH/2, SCR_HEIGHT/2, 150, {255,255,255,80}); // outer circle
	DrawCircleLines(SCR_WIDTH/2, SCR_HEIGHT/2,  15, {255,255,255,80}); // inner circle
}

void draw_ui(GameState *gs, bool debug = false){
	string score_text = to_string(gs->score_p1) + "-" + to_string(gs->score_p2);
	int text_size = MeasureText(score_text.c_str(), UI_SCORE_SIZE);
	DrawText(score_text.c_str(), (SCR_WIDTH-text_size)/2, SCR_PADDING, UI_SCORE_SIZE, WHITE);

	string p1_text = "Player 1 - UP/DOWN";
	int p1_text_size = MeasureText(p1_text.c_str(), 24);
	DrawText(p1_text.c_str(), (SCR_WIDTH/4-p1_text_size/2), SCR_HEIGHT-50, 24, {255,255,255,80});
	
	string p2_text = gs->auto_p2? "Computer (Press W/S to play!)" : "Player 2 - W/S";
	int p2_text_size = MeasureText(p2_text.c_str(), 24);
	DrawText(p2_text.c_str(), (SCR_WIDTH*3/4-p2_text_size/2), SCR_HEIGHT-50, 24, {255,255,255,80});

	if (debug) {
		vector<string> debug_strings = {
			"ball_direction: (" + to_string(gs->ball_direction.x)  + ',' + to_string(gs->ball_direction.y) + ')',
			"ball_pos: (" + to_string(gs->pos_ball.x)  + ',' + to_string(gs->pos_ball.y) + ')',
			"auto_p2: " + (string) (gs->auto_p2 ? "true" : "false"),
		};

		DrawFPS(SCR_PADDING,SCR_PADDING);
		for (int i = 1; i <= debug_strings.size(); i++){
			DrawText(debug_strings[i-1].c_str(), SCR_PADDING, SCR_PADDING+20*i, 20, WHITE);
		}
	}

}

void update_ball_pos(GameState *gs){
	if (
		// P1 collision
		gs->pos_ball.x-BALL_RADIUS <= gs->pos_p1.x+PLYR_WIDTH &&
		gs->pos_p1.y <= gs->pos_ball.y &&
		gs->pos_ball.y <= gs->pos_p1.y+PLYR_HEIGHT
		||
		// P2 collision
		gs->pos_p2.x <= gs->pos_ball.x && 
		gs->pos_p2.y <= gs->pos_ball.y &&
		gs->pos_ball.y <= gs->pos_p2.y+PLYR_HEIGHT
	) 
		gs->ball_direction.x *= -1;

	if (
		// Top wall
		gs->pos_ball.y <= SCR_PADDING
		||
		// Bottom wall
		SCR_HEIGHT-SCR_PADDING <= gs->pos_ball.y
	)
		gs->ball_direction.y *= -1;

	gs->pos_ball.x += gs->ball_direction.x*BALL_VELOCITY;
	gs->pos_ball.y += gs->ball_direction.y*BALL_VELOCITY;
}

void update_p2(GameState *gs){
	if (gs->pos_ball.y-PLYR_HEIGHT/2 > gs->pos_p2.y && gs->pos_p2.y+PLYR_HEIGHT < SCR_HEIGHT-SCR_PADDING)
		gs->pos_p2.y += PLYR_VELOCITY;
	else if (gs->pos_p2.y > SCR_PADDING) 
		gs->pos_p2.y -= PLYR_VELOCITY;
}

GameState start_round(int score_p1 = 0, int score_p2 = 0){
	GameState gs = {
		.score_p1=score_p1,
		.score_p2=score_p2,
	};

	if (GetRandomValue(0,1) == 0){
		gs.ball_direction.x *= -1;
	}
	if (GetRandomValue(0,1) == 0){
		gs.ball_direction.y *= -1;
	}


	return gs;
}

void check_for_round_end(GameState *gs){
	if (gs->pos_ball.x < 0){
		*gs = start_round(gs->score_p1, gs->score_p2+1);
		return;
	}
	if (gs->pos_ball.x > SCR_WIDTH){
		*gs = start_round(gs->score_p1+1, gs->score_p2);
		return;
	}
}

void handle_controls(GameState *gs){
	// Restart
	if (IsKeyDown(KEY_R)) {
		*gs = start_round();
	}
	
	// P1 controls
	if (IsKeyDown(KEY_DOWN) && gs->pos_p1.y+PLYR_HEIGHT < SCR_HEIGHT-SCR_PADDING){
		gs->pos_p1.y += PLYR_VELOCITY;
	} else if (IsKeyDown(KEY_UP) && gs->pos_p1.y > SCR_PADDING) {
		gs->pos_p1.y -= PLYR_VELOCITY;
	}

	// P2 controls
	if (IsKeyDown(KEY_S) && gs->pos_p2.y+PLYR_HEIGHT < SCR_HEIGHT-SCR_PADDING){
		gs->auto_p2 = false;
		gs->pos_p2.y += PLYR_VELOCITY;
	} else if (IsKeyDown(KEY_W) && gs->pos_p2.y > SCR_PADDING) {
		gs->auto_p2 = false;
		gs->pos_p2.y -= PLYR_VELOCITY;
	}
}

int main ()
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(SCR_WIDTH, SCR_HEIGHT, "Pong");
	
	GameState gs = start_round();

	while (!WindowShouldClose())
	{
		check_for_round_end(&gs);
		handle_controls(&gs);

		BeginDrawing();
		ClearBackground(BLACK);
		draw_arena();
		draw_entities(&gs);
		update_ball_pos(&gs);
		if (gs.auto_p2) update_p2(&gs);
		draw_ui(&gs, true);
		EndDrawing();
	}

	CloseWindow();
	return 0;
}
