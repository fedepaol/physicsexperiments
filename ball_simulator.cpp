#include <SDL2/SDL.h>
#include <box2d/box2d.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 800
#define PIXELS_PER_METER 50.0f

typedef struct {
    float friction;
    float ballWeight;
    float angle;
    bool started;
} SimParams;

void renderCircle(SDL_Renderer* renderer, int centerX, int centerY, int radius) {
    for (int w = 0; w < radius * 2; w++) {
        for (int h = 0; h < radius * 2; h++) {
            int dx = radius - w;
            int dy = radius - h;
            if ((dx*dx + dy*dy) <= (radius * radius)) {
                SDL_RenderDrawPoint(renderer, centerX + dx, centerY + dy);
            }
        }
    }
}

void renderText(SDL_Renderer* renderer, const char* text, int x, int y) {
    // Simple text rendering would require SDL_ttf, so we'll skip this for now
    // In a full implementation, you'd use SDL_ttf to render text
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL initialization failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Ball on Inclined Plane Simulator",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        printf("Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Renderer creation failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Simulation parameters
    SimParams params = {
        .friction = 0.3f,
        .ballWeight = 1.0f,
        .angle = 30.0f,
        .started = false
    };

    // Box2D world
    b2Vec2 gravity(0.0f, 9.81f);
    b2World* world = new b2World(gravity);

    // Create ground body (inclined plane)
    b2BodyDef groundBodyDef;
    groundBodyDef.type = b2_staticBody;
    groundBodyDef.position.Set(12.0f, 10.0f);
    groundBodyDef.angle = params.angle * M_PI / 180.0f;
    b2Body* groundBody = world->CreateBody(&groundBodyDef);

    b2PolygonShape groundBox;
    groundBox.SetAsBox(8.0f, 0.2f);
    b2FixtureDef groundFixtureDef;
    groundFixtureDef.shape = &groundBox;
    groundFixtureDef.friction = params.friction;
    groundBody->CreateFixture(&groundFixtureDef);

    // Create ball body
    b2BodyDef ballBodyDef;
    ballBodyDef.type = b2_dynamicBody;
    ballBodyDef.position.Set(6.0f, 5.0f);
    b2Body* ballBody = world->CreateBody(&ballBodyDef);

    b2CircleShape circle;
    circle.m_radius = 0.5f;
    b2FixtureDef ballFixtureDef;
    ballFixtureDef.shape = &circle;
    ballFixtureDef.density = params.ballWeight;
    ballFixtureDef.friction = params.friction;
    ballFixtureDef.restitution = 0.3f;
    ballBody->CreateFixture(&ballFixtureDef);

    // Main loop
    bool running = true;
    SDL_Event event;
    Uint32 lastTime = SDL_GetTicks();
    float timeAccumulator = 0.0f;
    const float timeStep = 1.0f / 60.0f;

    printf("Controls:\n");
    printf("F/f: Decrease/Increase friction (Current: %.2f)\n", params.friction);
    printf("W/w: Decrease/Increase ball weight (Current: %.2f)\n", params.ballWeight);
    printf("A/a: Decrease/Increase angle (Current: %.2f)\n", params.angle);
    printf("SPACE: Start simulation\n");
    printf("R: Reset simulation\n");
    printf("ESC: Quit\n");

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            } else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE:
                        running = false;
                        break;
                    case SDLK_SPACE:
                        params.started = true;
                        printf("Simulation started!\n");
                        break;
                    case SDLK_r:
                        // Reset simulation
                        params.started = false;
                        world->DestroyBody(ballBody);
                        world->DestroyBody(groundBody);
                        
                        // Recreate ground with new angle and friction
                        groundBodyDef.angle = params.angle * M_PI / 180.0f;
                        groundBody = world->CreateBody(&groundBodyDef);
                        groundFixtureDef.friction = params.friction;
                        groundBody->CreateFixture(&groundFixtureDef);
                        
                        // Recreate ball
                        ballBodyDef.position.Set(6.0f, 5.0f);
                        ballBody = world->CreateBody(&ballBodyDef);
                        ballFixtureDef.density = params.ballWeight;
                        ballFixtureDef.friction = params.friction;
                        ballBody->CreateFixture(&ballFixtureDef);
                        
                        printf("Reset! Friction: %.2f, Weight: %.2f, Angle: %.2f\n", 
                               params.friction, params.ballWeight, params.angle);
                        break;
                    case SDLK_f:
                        params.friction = fmaxf(0.0f, params.friction - 0.05f);
                        printf("Friction: %.2f\n", params.friction);
                        break;
                    case SDLK_v:
                        params.friction = fminf(1.0f, params.friction + 0.05f);
                        printf("Friction: %.2f\n", params.friction);
                        break;
                    case SDLK_w:
                        params.ballWeight = fmaxf(0.1f, params.ballWeight - 0.1f);
                        printf("Ball weight: %.2f\n", params.ballWeight);
                        break;
                    case SDLK_e:
                        params.ballWeight = fminf(5.0f, params.ballWeight + 0.1f);
                        printf("Ball weight: %.2f\n", params.ballWeight);
                        break;
                    case SDLK_a:
                        params.angle = fmaxf(0.0f, params.angle - 5.0f);
                        printf("Angle: %.2f\n", params.angle);
                        break;
                    case SDLK_d:
                        params.angle = fminf(90.0f, params.angle + 5.0f);
                        printf("Angle: %.2f\n", params.angle);
                        break;
                }
            }
        }

        // Update physics
        Uint32 currentTime = SDL_GetTicks();
        float deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;
        
        if (params.started) {
            timeAccumulator += deltaTime;
            while (timeAccumulator >= timeStep) {
                world->Step(timeStep, 8, 3);
                timeAccumulator -= timeStep;
            }
        }

        // Render
        SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);
        SDL_RenderClear(renderer);

        // Get ball position and rotation
        b2Vec2 ballPos = ballBody->GetPosition();
        float ballAngle = ballBody->GetAngle();
        
        // Get ground position and rotation
        b2Vec2 groundPos = groundBody->GetPosition();
        float groundAngle = groundBody->GetAngle();

        // Draw inclined plane
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        float planeLength = 8.0f;
        float planeWidth = 0.2f;
        
        b2Vec2 corners[4];
        corners[0].Set(-planeLength, -planeWidth);
        corners[1].Set(planeLength, -planeWidth);
        corners[2].Set(planeLength, planeWidth);
        corners[3].Set(-planeLength, planeWidth);
        
        SDL_Point points[5];
        for (int i = 0; i < 4; i++) {
            float c = cosf(groundAngle);
            float s = sinf(groundAngle);
            b2Vec2 rotated;
            rotated.x = c * corners[i].x - s * corners[i].y;
            rotated.y = s * corners[i].x + c * corners[i].y;
            b2Vec2 world;
            world.x = groundPos.x + rotated.x;
            world.y = groundPos.y + rotated.y;
            points[i].x = (int)(world.x * PIXELS_PER_METER);
            points[i].y = (int)(world.y * PIXELS_PER_METER);
        }
        points[4] = points[0];
        
        for (int i = 0; i < 4; i++) {
            SDL_RenderDrawLine(renderer, points[i].x, points[i].y, 
                             points[i+1].x, points[i+1].y);
        }

        // Fill the plane
        for (int i = points[0].y; i <= points[3].y; i++) {
            SDL_RenderDrawLine(renderer, points[0].x, i, points[1].x, i);
        }

        // Draw ball
        SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255);
        int ballX = (int)(ballPos.x * PIXELS_PER_METER);
        int ballY = (int)(ballPos.y * PIXELS_PER_METER);
        int ballRadius = (int)(0.5f * PIXELS_PER_METER);
        renderCircle(renderer, ballX, ballY, ballRadius);

        // Draw ball orientation line
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        float c = cosf(ballAngle);
        float s = sinf(ballAngle);
        b2Vec2 lineEnd;
        lineEnd.x = c * 0.5f - s * 0.0f;
        lineEnd.y = s * 0.5f + c * 0.0f;
        SDL_RenderDrawLine(renderer, ballX, ballY,
                         ballX + (int)(lineEnd.x * PIXELS_PER_METER),
                         ballY + (int)(lineEnd.y * PIXELS_PER_METER));

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    // Cleanup
    delete world;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
