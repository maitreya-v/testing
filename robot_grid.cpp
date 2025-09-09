#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Robot {
private:
    int x;
    int y;
    int direction;  // 0: North, 1: East, 2: South, 3: West
    vector<vector<int>> obstacles;
    const int WORLD_SIZE = 5;  // 5x5 world

    bool isValidPosition(int newX, int newY) {
        // Check if position is within world boundaries and not blocked
        return newX >= 0 && newX < WORLD_SIZE && 
               newY >= 0 && newY < WORLD_SIZE &&
               !isBlocked(newX, newY);
    }

public:
    Robot(int x, int y, int direction): x(x), y(y), direction(direction) {
        // Add a border of obstacles around the world
        for (int i = 0; i < WORLD_SIZE; i++) {
            obstacles.push_back({i, -1});              // Bottom border
            obstacles.push_back({i, WORLD_SIZE});      // Top border
            obstacles.push_back({-1, i});              // Left border
            obstacles.push_back({WORLD_SIZE, i});      // Right border
        }
        
        // Add some internal obstacles
        vector<vector<int>> internalObstacles = {
            {1, 1}, {1, 3}, {3, 1}, {3, 3},  // Corners
            {2, 0}, {2, 4},          // Vertical line
            {0, 2}, {4, 2}                   // Horizontal line
        };
        
        for (const auto& obs : internalObstacles) {
            obstacles.push_back(obs);
        }
    }

    bool isBlocked(int x, int y) {
        for(auto obstacle: obstacles) {
            if(obstacle[0] == x && obstacle[1] == y) {
                return true;
            }
        }
        return false;
    }
    
    void moveForward() {
        int newX = x;
        int newY = y;
        
        // Calculate new position based on direction
        switch(direction) {
            case 0: newY--; break; // North
            case 1: newX++; break; // East
            case 2: newY++; break; // South
            case 3: newX--; break; // West
        }
        
        // Only update position if the new position is valid
        if (isValidPosition(newX, newY)) {
            x = newX;
            y = newY;
            cout << "Moved to (" << x << ", " << y << ")" << endl;
        } else {
            cout << "Cannot move in that direction - blocked or out of bounds!" << endl;
        }
    }
    
    void turnLeft() {
        direction = (direction + 3) % 4; // +3 is equivalent to -1 mod 4
        cout << "Turned left, now facing " << getDirectionName() << endl;
    }
    
    void turnRight() {
        direction = (direction + 1) % 4;
        cout << "Turned right, now facing " << getDirectionName() << endl;
    }
    
    string getDirectionName() {
        switch(direction) {
            case 0: return "North";
            case 1: return "East";
            case 2: return "South";
            case 3: return "West";
            default: return "Unknown";
        }
    }
    
    void printWorld() {
        cout << "\n  ";
        for (int i = 0; i < WORLD_SIZE; i++) cout << i << " ";
        cout << "\n";
        
        for (int y = 0; y < WORLD_SIZE; y++) {
            cout << y << " ";
            for (int x = 0; x < WORLD_SIZE; x++) {
                if (x == this->x && y == this->y) {
                    // Show robot with direction
                    char dirChar;
                    switch(direction) {
                        case 0: dirChar = '^'; break; // North
                        case 1: dirChar = '>'; break; // East
                        case 2: dirChar = 'v'; break; // South
                        case 3: dirChar = '<'; break; // West
                        default: dirChar = 'R';
                    }
                    cout << dirChar << " ";
                } else if (isBlocked(x, y)) {
                    cout << "# ";  // Obstacle
                } else {
                    cout << ". ";  // Empty space
                }
            }
            cout << "\n";
        }
        cout << "\n";
    }
    
    void printStatus() {
        cout << "Robot at (" << x << ", " << y << ") facing " << getDirectionName() << "\n";
    }
};  

int main() {
    // Create a robot at position (2,2) facing North (0)
    Robot robot(2, 2, 0);
    
    cout << "=== Robot Simulator ===\n";
    cout << "# = Obstacle, ^/v/</> = Robot facing direction\n\n";
    
    // Initial state
    robot.printWorld();
    robot.printStatus();
    
    // Test movement in all directions
    cout << "\n=== Testing Movement ===\n";
    
    // Try to move North (should be blocked by obstacle at (2,1))
    cout << "\nAttempting to move North...\n";
    robot.moveForward();
    robot.printWorld();
    
    // Turn right (East) and move
    cout << "\nTurning right...\n";
    robot.turnRight();
    robot.printWorld();
    
    // Try to move East (should be blocked by obstacle at (3,2))
    cout << "\nAttempting to move East...\n";
    robot.moveForward();
    robot.printWorld();
    
    // Turn right (South) and move
    cout << "\nTurning right...\n";
    robot.turnRight();
    robot.printWorld();
    
    // Try to move South (should be blocked by obstacle at (2,3))
    cout << "\nAttempting to move South...\n";
    robot.moveForward();
    robot.printWorld();
    
    // Turn right (West) and move
    cout << "\nTurning right...\n";
    robot.turnRight();
    robot.printWorld();
    
    // Try to move West (should be blocked by obstacle at (1,2))
    cout << "\nAttempting to move West...\n";
    robot.moveForward();
    robot.printWorld();
    
    // Try moving to an open space
    cout << "\nTurning left twice to face East...\n";
    robot.turnLeft();
    robot.turnLeft();
    robot.printWorld();
    
    cout << "\nMoving to (3,2) which is blocked by an obstacle...\n";
    robot.moveForward();
    robot.printWorld();
    
    cout << "\n=== Final State ===\n";
    robot.printStatus();
    
    return 0;
}

// [0, 0, 0, 0, 0]
// [0, 0, 0, 0, 0]
// [0, 0, 0, 0, 0]
// [0, 0, 0, 0, 0]
// [0, 0, 0, 0, 0]
