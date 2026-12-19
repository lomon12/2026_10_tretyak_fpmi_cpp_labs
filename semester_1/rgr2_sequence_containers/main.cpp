#include "MusicManager.h"
#include <iostream>

int main() {
    MusicManager manager(3, 2);

    Track t1 = {201, 180, "T3", {"vov"}};
    Track t2 = {202, 210, "T2", {"gov", "bob"}};
    Track t3 = {203, 195, "T1", {"vov"}};
    Track t4 = {204, 240, "qf", {"dod"}};
    Track t5 = {205, 160, "al", {"fof"}};
    Track duplicate = {201, 150, "dp", {"xox"}};
    manager.add_track(t1);
    manager.add_track(t2);
    manager.add_track(t3);
    manager.add_track(duplicate);
    manager.print_tracklist();
    manager.play_track(1);
    manager.next_track(2);
    manager.next_track(5);
    manager.previous_track(1);
    manager.previous_track(5);
    manager.play_track(99);
    manager.print_tracklist();
    manager.swap_tracks(2, 3);
    manager.swap_tracks(1, 10);
    manager.print_tracklist();
    manager.play_next();
    manager.add_to_q_back(t5);
    manager.add_to_q_front(t4);
    manager.add_to_q_front(duplicate);
    manager.print_q();
    manager.play_next();
    manager.play_next();
    manager.print_q();
    manager.print_history();
    manager.remove_from_history(104);
    manager.remove_from_history(999);
    manager.print_history();
    manager.save_history();

    return 0;
}
