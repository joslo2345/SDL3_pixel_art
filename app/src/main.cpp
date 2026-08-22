#include "app.hpp"

int main(int argc, char* argv[]) {
  pixelart_app::App app;
  if (!app.Init()) {
    return 1;
  }
  app.Run();
  app.Shutdown();
  return 0;
}
