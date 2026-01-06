#include <chrono>

namespace Game
{
    enum class GameState {
        MENU,       // press enter to start
        PREPARE,    // four-beat countdown
        PLAYING,    // actively playing the game
        PAUSED,     // game is paused
        GAMEOVER    // game has ended
    };
    class GameManager
    {
    public:
        static GameManager& getInstance() {
            static GameManager instance;
            return instance;
        }

        void PrepareGame();
        void StartGame();
        void PauseGame();
        void ResumeGame();
        void EndGame();
        void ResetGame();
        GameState getCurrentState() const { return currentState; }
        double getCurrentTimeMS();
        void updateTimerCallback();
    private:
        GameManager() = default;
        ~GameManager() = default;

        // Game state variables
        GameState currentState = GameState::MENU;
        double prepareTimeMS = 0.0;
        double prepareDurationMS;
        std::chrono::steady_clock::time_point lastFrameTime;
        int prepareCount = 0;
        void prepareBeat();
    };
    void Init();
    void RenderCallback(); // callback for each glut updating event
}