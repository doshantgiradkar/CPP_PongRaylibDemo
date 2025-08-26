class IGame {
public:
    virtual ~IGame() = default; // Virtual destructor is a must!

    // Called once when the game starts. Load assets here.
    virtual void Init() = 0;

    // Called every frame. `deltaTime` is the time in seconds since the last frame.
    virtual void Update(float deltaTime) = 0;

    // Called every frame after Update. All drawing happens here.
    virtual void Render() = 0;

    // Called when the game is about to close. Unload assets here.
    virtual void Shutdown() = 0;

    // --- For future Android compatibility ---
    // Called when the app is sent to the background.
    virtual void OnPause() {} // Optional to implement
    // Called when the app is brought back to the foreground.
    virtual void OnResume() {} // Optional to implement
};
