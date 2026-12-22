#include "MusicManager.h"

int main() {
    MusicManager manager(3, 2);

    Track t1 = {201, 180, "T3", {"vov"}};
    Track t2 = {202, 210, "T2", {"gov", "bob"}};
    Track t3 = {203, 195, "T1", {"vov"}};

    manager.add_track(t1);
    manager.add_track(t2);
    manager.add_track(t1);
    manager.print_tracklist();

    manager.play_track(1);
    manager.next_track(1);
    manager.previous_track(1);
    manager.swap_tracks(1, 2);

    manager.add_to_q_front(t3);
    manager.print_q();
    manager.play_next();

    manager.print_history();
    manager.remove_from_history(201);

    return 0;
}
