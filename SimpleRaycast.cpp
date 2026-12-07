#include "Engine.h"

#define PI 3.14159265358979323846


class Tile
{
    public:
    Rectangle outsideRect;
    Rectangle insideRect;
    Vector2 position;
    Vector2 size;

    bool solid;

    Tile(SDL_Renderer* renderer, Vector2 position, Vector2 size, bool solid)
        : outsideRect(renderer, SDL_Color{255, 255, 255, 255}, position, size),
          insideRect(renderer, SDL_Color{0, 0, 0, 255}, position, size),
          position(position), size(size), solid(solid)
    {
        outsideRect.SetFilled(false);
        insideRect.SetFilled(true);
    }
    void UpdateRects()
    {
        if(solid)
        {
            insideRect.SetColor(SDL_Color{0, 0, 255, 255});
        }
        else
        {
            insideRect.SetColor(SDL_Color{0, 0, 0, 255});
        }
        insideRect.Draw();
        outsideRect.Draw();
        outsideRect.SetColor(SDL_Color{255, 255, 255, 255});
    }
};
class Map
{
    public:
        int layout[10][10] = {
            {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
            {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
            {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
            {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
            {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
            {1, 0, 1, 0, 1, 0, 1, 0, 0 ,1},
            {1 ,0 ,1 ,0 ,1 ,0 ,1 ,0 ,0 ,1},
            {1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1},
            {1 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,0 ,1},
            {1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1 ,1}
        };
        std::vector<Tile> tiles;

        Map(SDL_Renderer* renderer)
        {
            for(int y = 0; y < 10; y++)
            {
                for(int x = 0; x < 10; x++)
                {
                    bool solid = layout[y][x] == 1;
                    tiles.emplace_back(renderer, Vector2(x * 32, y * 32), Vector2(32, 32), solid);
                }
            }
        }
};
class RayCast
{
    public:
    Vector2 origin; //A
    Vector2 endpoint; //B
    float t;
    int steps = 300;
    bool hit = false;
    Vector2 hitPoint;

    void Cast(Map& map)
    {
        hit = false;
        for (int i = 0; i <= steps; i++)
        {
            t = (float)i / (float)steps;
            Vector2 point = origin + (endpoint - origin) * t;

            point = Vector2(std::floor(point.x / 32), std::floor(point.y / 32));

            if (point.x < 0 || point.x >= 10 || point.y < 0 || point.y >= 10)
            {
                hit = false;
                break;
            }

            Tile& tile = map.tiles[int(point.y) * 10 + int(point.x)];
            if (tile.solid)
            {
                hit = true;
                hitPoint = origin + (endpoint - origin) * t;
                tile.outsideRect.SetColor(SDL_Color{255, 0, 0, 255});
                break;
            }
            else
            {
                hit = false;
            }
        }
    }   
    
};

class SecondRayCast
{
public:
    Vector2 origin;
    Vector2 endpoint;

    bool hit = false;
    Vector2 hitPoint;

    //RAYDATA
    float h;
    float distance;
    float k = 10240.0f;
    float drawpoint;
    float angle;

    void Cast(Map& map)
    {
        hit = false;
        float dx = endpoint.x - origin.x;
        float dy = endpoint.y - origin.y;

        int steps = std::max(std::abs(dx), std::abs(dy));
        if (steps == 0) return;
        float xIncrement = dx / steps;
        float yIncrement = dy / steps;

        Vector2 currentPoint = origin;
    
        for (int i = 0; i <= steps; i++)
        {
            Vector2 gridPoint = Vector2(std::floor(currentPoint.x / 32), std::floor(currentPoint.y / 32));

            if (gridPoint.x < 0 || gridPoint.x >= 10 || gridPoint.y < 0 || gridPoint.y >= 10)
            {
                hit = false;
                break;
            }

            Tile& tile = map.tiles[int(gridPoint.y) * 10 + int(gridPoint.x)];
            if (tile.solid)
            {
                hit = true;
                hitPoint = Vector2(currentPoint.x, currentPoint.y);
                tile.outsideRect.SetColor(SDL_Color{255, 0, 0, 255});
                distance = sqrt(pow((hitPoint-origin).x, 2) + pow((hitPoint-origin).y, 2));
                distance *= cos(angle);
                if(distance < 32)
                {
                    h = 360;
                }
                else 
                {
                    h = k/distance;
                }
                drawpoint = 160 - h/2;
                break;
            }
            currentPoint.x += xIncrement;
            currentPoint.y += yIncrement;
        }
    }
};
class Mouse
{
    public:
    Vector2 position;
    void Update()
    {
        float x, y;
        SDL_GetMouseState(&x, &y);
        position = Vector2(x, y);
    }
};

class Player
{
    public:
    Vector2 position;
    Rectangle rect;
    float rotation = 0.0f; // en radianes
    float ViewAngle = PI/3.0f; // en radianes

    int RayCount = 50;

    std::vector<SecondRayCast> rays;
    std::vector<Line> lines;

    Player(SDL_Renderer* renderer, Vector2 position, Vector2 size)
        : position(position), rect(renderer, SDL_Color{255, 255, 255, 255}, position, size), ViewAngle(PI/3.0f)
    {
        rect.SetFilled(true);
        for (int i = 0; i < ViewAngle*RayCount; i++)
        {
            rays.emplace_back();
        }
        for (int i = 0; i < ViewAngle*RayCount; i++)
        {
            lines.emplace_back(renderer, SDL_Color{255, 0, 0, 255}, position, position);
        }
    }

    void UpdateRays(Map& map)
    {
        float angleIncrement = ViewAngle / rays.size();
        for (size_t i = 0; i < rays.size(); i++)
        {
            float angle = -ViewAngle / 2.0f + i * angleIncrement;
            rays[i].origin = position + Vector2(8, 8);
            rays[i].endpoint = position + Vector2(8, 8) + Vector2(std::cos(rotation + angle) * 600, std::sin(rotation + angle) * 600);
            rays[i].angle = angle; //No me esperaba que corregir el efecto ojo de pez fuera tan facil

            rays[i].Cast(map);

            lines[i].SetLine(rays[i].origin, rays[i].hit ? rays[i].hitPoint : rays[i].endpoint);
        }
    }

    void DrawPlayer()
    {
        rect.SetPosition(position);
        rect.Draw();
        for (auto& line : lines)
        {
            line.Draw();
        }
    }

    void MovePlayer(Input& input, float dt)
    {
        
        if(input.IsDown(SDL_SCANCODE_W))
        {
            position.x += std::cos(rotation) * 100 * dt;
            position.y += std::sin(rotation) * 100 * dt;
        }
        if(input.IsDown(SDL_SCANCODE_S))
        {
            position.x -= std::cos(rotation) * 100 * dt;
            position.y -= std::sin(rotation) * 100 * dt;
        }
        if(input.IsDown(SDL_SCANCODE_A))
        {
            rotation -= 2 * dt;
        }
        if(input.IsDown(SDL_SCANCODE_D))
        {
            rotation += 2 * dt;
        }
    }

};

void PlayerCollision(Player& player, Map& map)
{
    int startX = std::max(0, (int)std::floor(player.position.x / 32));
    int endX   = std::min(9, (int)std::floor((player.position.x + player.rect.GetSize().x) / 32));
    int startY = std::max(0, (int)std::floor(player.position.y / 32));
    int endY   = std::min(9, (int)std::floor((player.position.y + player.rect.GetSize().y) / 32));

    for (int y = startY; y <= endY; y++)
    {
        for (int x = startX; x <= endX; x++)
        {
            Tile& tile = map.tiles[y * 10 + x];
            if (!tile.solid) continue;

            // Use RectRectHit to get the collision normal and depth
            Hit hit = Collision::RectRectHit(player.rect.GetRect(), tile.outsideRect.GetRect());
            if (hit.collided)
            {
                // Push the player out of the solid tile
                player.position += hit.normal * hit.depth;
                player.rect.SetPosition(player.position);
            }
        }
    }
}

class Displayer
{
    public:
        int franjas;
    Displayer(Player& player)
    {
        franjas = player.rays.size();

    }

    void UpdateDisplay(SDL_Renderer* renderer, Player& player)
    {
        //Dato curioso, la primera vez no sabia que esto funcionaria, lo puse para ver solo uno. Todavia me cuesta entender que fucnione bien. If it works it works ig.
        for(int i = 0; i < player.rays.size(); i++)
        {
            int block = i*(320/player.rays.size()) + 320;
            float intensity = 1.0f / (1.0f + player.rays[i].distance * 0.01f);
            Uint8 color = 255*intensity;
            Rectangle rect = Rectangle(renderer, SDL_Color{color,color,color,255}, Vector2(block, 160 - player.rays[i].h/2), 
                                                Vector2(320/player.rays.size(), player.rays[i].h));
            rect.Draw();
        }
    }

};
int main()
{
    Window window("Simple Raycast", 640, 320);
    if (!window.IsValid()) return 1;
    Map map(window.GetRenderer());
    Timer timer(60);
    Mouse mouse;
    Player player(window.GetRenderer(), Vector2(160, 160), Vector2(16, 16));
    Input input;
    Displayer displayer = Displayer(player);
    while (true)
    {
        float dt = timer.Tick();
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                return 0;
            }
        }
        PlayerCollision(player,map);
        input.Update();
        window.Clear(SDL_Color{0, 0, 0, 255});
        player.MovePlayer(input, dt);
        mouse.Update();
        player.UpdateRays(map);
        for(auto& tile : map.tiles)
        {
            tile.UpdateRects();
        }
        displayer.UpdateDisplay(window.GetRenderer(),player);
        player.DrawPlayer();
        window.Present();
        timer.Wait();
    }

    return 0;
}
