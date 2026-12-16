import mkui;
import mixer.screen;

int main() {
    Mk::Window<Mixer> app(Mk::Floating{}.size(1100, 610));
    app.show();
    return Mk::engine().run();
}
