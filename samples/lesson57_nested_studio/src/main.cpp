import mkui;
import edit.screen;

int main() {
    Mk::Window<ClipEditor> app(Mk::Floating{}.size(1210, 660));
    app.show();
    return Mk::engine().run();
}
