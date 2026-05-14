
#include "menu.hpp"
#include "parts.hpp"
#include "app_path.hpp"
#include "log.hpp"

//int main(int argc, char* argv[]) {
int 
main() {
    helper::Log& LOG__ = helper::Log::instance();
    // auto const& == std::filesystem::directory_entry
    try {
        for (auto const& dir_entry : 
            std::filesystem::directory_iterator{helper::app_path::GetProjectPath() / "confs"}) {
            LOG__.Trace("test");
            tcash_core::Menu main_menu{dir_entry};
            main_menu.TrapMenuLoop();
        }
    }
    catch (std::exception ex) {
        LOG__.Trace(ex.what());
    }


    return 0;
}
