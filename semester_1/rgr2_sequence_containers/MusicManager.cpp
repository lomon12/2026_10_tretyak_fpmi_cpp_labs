#include "MusicManager.h"

bool MusicManager::is_id_unique(int id) {
    for (const auto& track : play_list) {
        if (track.id == id)
            return false;
    }
    for (const auto& track : play_q) {
        if (track.id == id)
            return false;
    }
    for (const auto& track : history) {
        if (track.id == id)
            return false;
    }
    return true;
}

void MusicManager::add_track(const Track& track) {
    if (!is_id_unique(track.id)) {
        std::cout << "Track with this ID already exists!\n";
        return;
    }
    play_list.push_back(track);
}

void MusicManager::play_track(int number) {
    if (number < 1 || number > static_cast<int>(play_list.size())) {
        std::cout << "invalid track number!\n";
        return;
    }

    current_track_index = number - 1;
    const Track& track = play_list[current_track_index];
    std::cout << "now playing: " << track.title << "\n";
    add_to_historylist(track);
}

void MusicManager::next_track(int count) {
    if (count < 1) {
        std::cout << "Count must be at least 1!\n";
        return;
    }
    if (current_track_index == -1) {
        std::cout << "No active track in playlist!\n";
        return;
    }

    int temp = current_track_index + count;
    if (temp >= static_cast<int>(play_list.size())) {
        std::cout << "End of playlist\n";
        return;
    }

    play_track(temp + 1);
}

void MusicManager::previous_track(int count) {
    if (count < 1) {
        std::cout << "Count must be at least 1!\n";
        return;
    }
    if (current_track_index == -1) {
        std::cout << "No active track in playlist!\n";
        return;
    }

    int temp = current_track_index - count;
    if (temp < 0) {
        std::cout << "Start of playlist reached!\n";
        return;
    }

    play_track(temp + 1);
}

void MusicManager::swap_tracks(int first, int second) {
    int size = static_cast<int>(play_list.size());
    if (first < 1 || first > size || second < 1 || second > size) {
        std::cout << "invalid track numbers!\n";
        return;
    }

    std::swap(play_list[first - 1], play_list[second - 1]);

    if (current_track_index == first - 1) {
        current_track_index = second - 1;
    } else if (current_track_index == second - 1) {
        current_track_index = first - 1;
    }
}

void MusicManager::print_tracklist() {
    if (play_list.empty()) {
        std::cout << "Playlist is empty.\n";
        return;
    }

    for (int i = 0; i < static_cast<int>(play_list.size()); i++) {
        const Track& track = play_list[i];
        std::cout << i + 1 << ". "
                  << "Title: " << track.title << " | ID: " << track.id
                  << " | Duration: " << track.duration << "s"
                  << " | Singers: ";

        for (const std::string& singer : track.singers) {
            std::cout << singer << " ";
        }

        if (i == current_track_index) {
            std::cout << "[Playing]";
        }

        std::cout << "\n";
    }
}

void MusicManager::add_to_q_front(const Track& track) {
    if (!is_id_unique(track.id)) {
        std::cout << "Track with this ID already exists!\n";
        return;
    }
    play_q.push_front(track);
}

void MusicManager::add_to_q_back(const Track& track) {
    if (!is_id_unique(track.id)) {
        std::cout << "Track with this ID already exists!\n";
        return;
    }
    play_q.push_back(track);
}

void MusicManager::play_next() {
    if (play_q.empty()) {
        std::cout << "q is empty!\n";
        return;
    }

    Track track = play_q.front();
    std::cout << "Now playing from q: " << track.title << '\n';
    play_q.pop_front();
    current_track_index = -1;
    add_to_historylist(track);
}

void MusicManager::print_q() {
    if (play_q.empty()) {
        std::cout << "q is empty.\n";
        return;
    }

    int number = 1;
    for (const auto& track : play_q) {
        std::cout << number++ << ". " << track.title << " | ID: " << track.id << '\n';
    }
}

void MusicManager::add_to_historylist(const Track& track) {
    history.push_front(track);
    if (static_cast<int>(history.size()) > max_history_size) {
        history.pop_back();
    }

    tracks_since_save++;
    if (tracks_since_save >= save_interval) {
        save_history();
    }
}

void MusicManager::remove_from_history(int id) {
    bool flag = false;
    auto item = history.begin();

    while (item != history.end()) {
        if (item->id == id) {
            item = history.erase(item);
            flag = true;
        } else {
            item++;
        }
    }

    if (flag) {
        std::cout << "Track removed from history\n";
        save_history();
    } else {
        std::cout << "Track not found in history\n";
    }
}

void MusicManager::print_history() {
    if (history.empty()) {
        std::cout << "History is empty.\n";
        return;
    }

    int number = 1;
    for (const Track& track : history) {
        std::cout << number++ << ". " << track.title << " | ID: " << track.id
                  << " | Duration: " << track.duration << "s\n";
    }
}

void MusicManager::save_history() {
    std::ofstream file("history.txt");

    if (!file.is_open()) {
        std::cout << "Cannot open history.txt\n";
        return;
    }

    for (const Track& track : history) {
        file << track.id << ' ' << track.duration << ' ' << std::quoted(track.title) << ' '
             << track.singers.size();

        for (const auto& singer : track.singers) {
            file << ' ' << std::quoted(singer);
        }

        file << '\n';
    }

    if (file.good()) {
        tracks_since_save = 0;
        std::cout << "History saved\n";
    } else {
        std::cout << "Error saving history\n";
    }
}
