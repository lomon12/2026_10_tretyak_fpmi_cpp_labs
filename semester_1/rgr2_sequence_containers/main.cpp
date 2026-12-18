#include "MusicManager.h"
#include <limits>

Track create_track(MusicManager& manager) {
    Track track;

    std::cout << "Enter track ID: ";
    while (!(std::cin >> track.id) || !manager.is_id_unique(track.id)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "duplicate ID.Enter another ID: ";
    }

    std::cout << "Enter duration (seconds): ";
    while (!(std::cin >> track.duration) || track.duration < 1) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Enter positive seconds";
    }

    std::cin.ignore(1000, '\n');

    std::cout << "Enter track title: ";
    std::getline(std::cin, track.title);

    int singers_count;
    std::cout << "Enter number of singers: ";
    while (!(std::cin >> singers_count) || singers_count < 1) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "enter at least one singer: ";
    }

    std::cin.ignore(1000, '\n');

    for (int i = 0; i < singers_count; i++) {
        std::string singer;
        std::cout << "Enter singer " << i + 1 << ": ";
        std::getline(std::cin, singer);
        track.singers.push_back(singer);
    }

    return track;
}

int main() {
    MusicManager manager(5, 1);
    int choice = -1;

    do {
        std::cout << "\n1. Add track to playlist\n";
        std::cout << "2. Show playlist\n";
        std::cout << "3. Play track\n";
        std::cout << "4. Next track\n";
        std::cout << "5. Previous track\n";
        std::cout << "6. Swap tracks\n";
        std::cout << "7. Add track to queue front\n";
        std::cout << "8. Add track to queue back\n";
        std::cout << "9. Play next from queue\n";
        std::cout << "10. Show queue\n";
        std::cout << "11. Show history\n";
        std::cout << "12. Remove track from history\n";
        std::cout << "13. Save history\n";
        std::cout << "0. Exit\n";

        std::cout << "\nYour choice: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "input number from 1 to 13\n";
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: {
                Track track = create_track(manager);
                manager.add_track(track);
                break;
            }
            case 2: {
                manager.print_tracklist();
                break;
            }
            case 3: {
                int number;
                std::cout << "Enter track number: ";
                std::cin >> number;
                manager.play_track(number);
                break;
            }
            case 4: {
                int count;
                std::cout << "How many tracks forward? ";
                std::cin >> count;
                manager.next_track(count);
                break;
            }
            case 5: {
                int count;
                std::cout << "How many tracks backward? ";
                std::cin >> count;
                manager.previous_track(count);
                break;
            }
            case 6: {
                int first, second;
                std::cout << "Enter first track number: ";
                std::cin >> first;
                std::cout << "Enter second track number: ";
                std::cin >> second;
                manager.swap_tracks(first, second);
                break;
            }
            case 7: {
                Track track = create_track(manager);
                manager.add_to_q_front(track);
                break;
            }
            case 8: {
                Track track = create_track(manager);
                manager.add_to_q_back(track);
                break;
            }
            case 9: {
                manager.play_next();
                break;
            }
            case 10: {
                manager.print_q();
                break;
            }
            case 11: {
                manager.print_history();
                break;
            }
            case 12: {
                int id;
                std::cout << "Enter track ID: ";
                std::cin >> id;
                manager.remove_from_history(id);
                break;
            }
            case 13: {
                manager.save_history();
                break;
            }
            case 0: {
                manager.save_history();
                break;
            }
            default: {
                std::cout << "Unknown command!\n";
                break;
            }
        }

    } while (choice != 0);

    return 0;
}
