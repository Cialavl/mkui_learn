import mkui;
import setup.screen;

int main() {
    Mk::Window<RecordingSetup> app(Mk::Floating{}.size(850, 520));
    app.show();
    return Mk::engine().run();
}
