#include <string>
#include <iostream>
#include <vector>
#include "Track.h"
#include <list>
#include <algorithm>
#include <deque>
#include <fstream>

class MusicManager {
private:
    std::vector<Track> play_list;
    std::deque<Track> play_q;
    std::list<Track> history;
    int max_history_size;
    int save_interval;
    int current_track_index;
    int tracks_since_save;

public:
    MusicManager(int maxsize, int interval)
        : max_history_size(maxsize),
          save_interval(interval),
          current_track_index(-1),
          tracks_since_save(0) {
    }
    bool is_id_unique(int id);
    void add_track(const Track& track);
    void play_track(int number);
    void next_track(int count);
    void previous_track(int count);
    void swap_tracks(int first, int second);
    void print_tracklist();

    void add_to_q_front(const Track& track);
    void add_to_q_back(const Track& track);
    void play_next();
    void print_q();

    void add_to_historylist(const Track& track);
    void remove_from_history(int id);
    void save_history();
    void print_history();
};