#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <cctype> 
#include <sstream> 
#include <limits> 

using namespace std;

// --- Strategy Pattern ---
class PlayStrategy {
public:
    virtual void play(const string& song) = 0;
    virtual ~PlayStrategy() {}
};

class BasicPlayStrategy : public PlayStrategy {
public:
    void play(const string& song) {
        cout << "Playing song: " << song << " (Basic Quality)" << endl;
    }
};

class PremiumPlayStrategy : public PlayStrategy {
public:
    void play(const string& song) {
        cout << "Playing song: " << song << " (High Quality)" << endl;
    }
};

// --- Observer Pattern ---
class Observer {
public:
    virtual void update(const string& artistName, const class Album& newAlbum) = 0;
    virtual ~Observer() {}
};

class Album {
private:
    string title;
    vector<string> songs;
    string artistName;
public:
    Album(string title, string artistName) : title(title), artistName(artistName) {}
    void addSong(const string& song) {
        songs.push_back(song);
    }
    const string& getTitle() const {
        return title;
    }
    const vector<string>& getSongs() const {
        return songs;
    }
    const string& getArtistName() const {
        return artistName;
    }
};

class User : public Observer {
private:
    string name;
    vector<string> subscribedArtists;
    PlayStrategy* playStrategy;
public:
    User(string name, PlayStrategy* strategy = new BasicPlayStrategy()) : name(name),
        playStrategy(strategy) {}
    ~User () {
        delete playStrategy;
    }
    void subscribe(const string& artistName) {
        vector<string>::iterator it = find(subscribedArtists.begin(), subscribedArtists.end(), artistName);
        if (it == subscribedArtists.end()) {
            subscribedArtists.push_back(artistName);
            cout << name << " subscribed to " << artistName << endl;
        } else {
            cout << name << " is already subscribed to " << artistName << endl;
        }
    }
    void unsubscribe(const string& artistName) {
        vector<string>::iterator it = remove(subscribedArtists.begin(), subscribedArtists.end(), artistName);
        if (it != subscribedArtists.end()) {
            subscribedArtists.erase(it, subscribedArtists.end());
            cout << name << " unsubscribed from " << artistName << endl;
        } else {
            cout << name << " is not subscribed to " << artistName << endl;
        }
    }
    bool isSubscribedToArtist(const string& artistName) const {
        return find(subscribedArtists.begin(), subscribedArtists.end(), artistName) != subscribedArtists.end();
    }
    void update(const string& artistName, const Album& newAlbum) {
        cout << "Notification for " << name << ": New album '" << newAlbum.getTitle()
             << "' released by " << artistName << endl;
        cout << "Available songs: ";
        for (int i = 0; i < (int)newAlbum.getSongs().size(); ++i) {
            cout << newAlbum.getSongs()[i];
            if (i < (int)newAlbum.getSongs().size() - 1) cout << ", ";
        }
        cout << endl;
    }
    void playSong(const string& song) const {
        if (playStrategy) {
            playStrategy->play(song);
        } else {
            cout << "No play strategy set for " << name << endl;
        }
    }
    void setPlayStrategy(PlayStrategy* strategy) {
        if (playStrategy != strategy) {
            delete playStrategy;
            playStrategy = strategy;
        }
    }
    const string& getName() const {
        return name;
    }
    const vector<string>& getSubscribedArtists() const {
        return subscribedArtists;
    }
};

class Artist {
private:
    string name;
    vector<Observer*> subscribers;
    vector<Album> albums;
public:
    Artist(string name) : name(name) {}
    ~Artist() {
        subscribers.clear();
    }

    void subscribe(Observer* user) {
        vector<Observer*>::iterator it = find(subscribers.begin(), subscribers.end(), user);
        if (it == subscribers.end()) {
            subscribers.push_back(user);
        }
    }
    void unsubscribe(Observer* user) {
        vector<Observer*>::iterator it = remove(subscribers.begin(), subscribers.end(), user);
        if (it != subscribers.end()) {
            subscribers.erase(it, subscribers.end());
        }
    }
    void releaseAlbum(const Album& album) {
        albums.push_back(album);
        notifySubscribers(album);
    }
    void notifySubscribers(const Album& album) {
        for (int i = 0; i < (int)subscribers.size(); ++i) {
            if (subscribers[i]) {
                subscribers[i]->update(name, album);
            }
        }
    }
    const string& getName() const {
        return name;
    }
    const vector<Album>& getAlbums() const {
        return albums;
    }
};

class SubscriptionPlan {
public:
    virtual double getPrice() const = 0;
    virtual PlayStrategy* createPlayStrategy() const = 0;
    virtual string getName() const = 0;
    virtual ~SubscriptionPlan() {}
};

class BasicSubscription : public SubscriptionPlan {
public:
    double getPrice() const { return 9.99; }
    PlayStrategy* createPlayStrategy() const { return new BasicPlayStrategy(); }
    string getName() const { return "Basic"; }
};

class PremiumSubscription : public SubscriptionPlan {
public:
    double getPrice() const { return 19.99; }
    PlayStrategy* createPlayStrategy() const { return new PremiumPlayStrategy(); }
    string getName() const { return "Premium"; }
};

class MusicPlatform {
public:
    map<string, Artist*> artists;
    map<string, User*> users;
private:
    vector<SubscriptionPlan*> plans;
    map<string, string> songArtistMap; // Maps song name to artist name
public:
    MusicPlatform() {
        plans.push_back(new BasicSubscription());
        plans.push_back(new PremiumSubscription());
    }
    ~MusicPlatform() {
        for (map<string, Artist*>::iterator it = artists.begin(); it != artists.end(); ++it) {
            delete it->second;
        }
        for (map<string, User*>::iterator it = users.begin(); it != users.end(); ++it) {
            User* user = it->second;
            if (user) {
                // Before deleting a user, ensure they are unsubscribed from all artists
                for (map<string, Artist*>::iterator ait = artists.begin(); ait != artists.end(); ++ait) {
                    ait->second->unsubscribe(user);
                }
            }
            delete user;
        }
        for (unsigned int i = 0; i < plans.size(); ++i) {
            delete plans[i];
        }
    }
    void addArtist(const string& name) {
        if (artists.find(name) == artists.end()) {
            artists[name] = new Artist(name);
        }
    }
    User* createUser(const string& name) {
        if (users.find(name) == users.end()) {
            users[name] = new User(name);
            return users[name];
        } else {
            return users[name]; // Return existing user if name already exists
        }
    }
    void subscribeUserToArtist(const string& userName, const string& artistName) {
        User* user = NULL;
        Artist* artist = NULL;
        map<string, User*>::iterator uit = users.find(userName);
        if (uit != users.end()) user = uit->second;
        map<string, Artist*>::iterator ait = artists.find(artistName);
        if (ait != artists.end()) artist = ait->second;

        if (user && artist) {
            artist->subscribe(user);
            user->subscribe(artistName);
        }
    }
    void unsubscribeUserFromArtist(const string& userName, const string& artistName) {
        User* user = NULL;
        Artist* artist = NULL;
        map<string, User*>::iterator uit = users.find(userName);
        if (uit != users.end()) user = uit->second;
        map<string, Artist*>::iterator ait = artists.find(artistName);
        if (ait != artists.end()) artist = ait->second;

        if (user && artist) {
            artist->unsubscribe(user);
            user->unsubscribe(artistName);
        }
    }
    void artistReleasesAlbum(const string& artistName, const Album& album) {
        Artist* artist = NULL;
        map<string, Artist*>::iterator ait = artists.find(artistName);
        if (ait != artists.end()) {
            artist = ait->second;
        }
        if (artist) {
            artist->releaseAlbum(album);
            const vector<string>& songs = album.getSongs();
            for (unsigned int i = 0; i < songs.size(); ++i) {
                songArtistMap[songs[i]] = artistName; // Populate song-artist map
            }
        }
    }
    void applySubscriptionPlan(const string& userName, const string& planName) {
        User* user = NULL;
        map<string, User*>::iterator uit = users.find(userName);
        if (uit != users.end()) user = uit->second;

        if (user) {
            for (unsigned int i = 0; i < plans.size(); ++i) {
                if (plans[i]->getName() == planName) {
                    user->setPlayStrategy(plans[i]->createPlayStrategy());
                    break;
                }
            }
        }
    }
    void playUserSong(const string& userName, const string& songName) {
        User* user = NULL;
        map<string, User*>::iterator uit = users.find(userName);
        if (uit != users.end()) user = uit->second;

        if (!user) {
            cout << "User " << userName << " not found." << endl;
            return;
        }

        map<string, string>::iterator it = songArtistMap.find(songName);
        if (it == songArtistMap.end()) {
            cout << "Song '" << songName << "' not found on the platform." << endl;
            return;
        }

        string artistOfSong = it->second;

        if (user->isSubscribedToArtist(artistOfSong)) {
            user->playSong(songName);
        } else {
            cout << userName << " is not subscribed to " << artistOfSong << ". Cannot play '" << songName << "'." << endl;
        }
    }
    void displayAvailableArtists() const {
        cout << "Available Artists:" << endl;
        int i = 1;
        for (map<string, Artist*>::const_iterator it = artists.begin(); it != artists.end(); ++it) {
            cout << i << ". " << it->second->getName() << endl;
            i++;
        }
    }
    void displaySubscriptionPlans() const {
        cout << "Available Subscription Plans:" << endl;
        for (unsigned int i = 0; i < plans.size(); ++i) {
            cout << (i + 1) << ". " << plans[i]->getName() << ": $" << plans[i]->getPrice() << "/month" << endl;
        }
    }
};

bool isValidNameChar(char c) {
    return (isalpha(c) || c == ' ');
}
bool isValidName(const string& name) {
    for (unsigned int i = 0; i < name.size(); ++i) {
        if (!isValidNameChar(name[i])) {
            return false;
        }
    }
    return true;
}

int main() {
    MusicPlatform platform;

    // Add Artists
    platform.addArtist("Atif Aslam");
    platform.addArtist("Arijit Singh");
    platform.addArtist("Taylor Swift");
    platform.addArtist("Ed Sheeran"); // Added another artist for demonstration

    // Release Albums
    {
        Album album1("Best of Atif", "Atif Aslam");
        album1.addSong("Tera Hone Laga Hoon");
        album1.addSong("Jeene Laga Hoon");
        platform.artistReleasesAlbum("Atif Aslam", album1);

        Album album1_2("Doorie", "Atif Aslam");
        album1_2.addSong("Doorie");
        album1_2.addSong("Mahi Ve");
        platform.artistReleasesAlbum("Atif Aslam", album1_2);

        Album album2("Romantic Hits", "Arijit Singh");
        album2.addSong("Tum Hi Ho");
        album2.addSong("Channa Mereya");
        platform.artistReleasesAlbum("Arijit Singh", album2);

        Album album2_2("Melody King", "Arijit Singh");
        album2_2.addSong("Phir Mohabbat");
        album2_2.addSong("Kabira");
        platform.artistReleasesAlbum("Arijit Singh", album2_2);

        Album album3("Folklore", "Taylor Swift");
        album3.addSong("Cardigan");
        album3.addSong("Exile");
        platform.artistReleasesAlbum("Taylor Swift", album3);

        Album album4("Divide", "Ed Sheeran");
        album4.addSong("Shape of You");
        album4.addSong("Perfect");
        platform.artistReleasesAlbum("Ed Sheeran", album4);
    }

    string userName;
    cout << "Enter your full name (only letters and spaces allowed): ";
    getline(cin, userName);

    while (!isValidName(userName) || userName.empty()) {
        cout << "Invalid name! Please enter a valid full name containing only letters and spaces: ";
        getline(cin, userName);
    }

    User* user = platform.createUser(userName);
    if (!user) {
        cout << "Could not create user. Exiting." << endl;
        return 1;
    }

    char subscribeMore = 'y';
    do {
        cout << "\n--- Subscribe to Artists ---" << endl;
        platform.displayAvailableArtists();

        int artistChoice;
        cout << "Select an artist to subscribe (enter number): ";
        cin >> artistChoice;

        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        vector<string> artistNames;
        for (map<string, Artist*>::const_iterator it = platform.artists.begin(); it != platform.artists.end(); ++it) {
            artistNames.push_back(it->second->getName());
        }

        if (artistChoice >= 1 && artistChoice <= (int)artistNames.size()) {
            string selectedArtistName = artistNames[artistChoice - 1];
            platform.subscribeUserToArtist(userName, selectedArtistName);
        } else {
            cout << "Invalid artist choice. Please try again." << endl;
        }

        cout << "Do you want to subscribe to any other artist? (y/n): ";
        cin >> subscribeMore;
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
        subscribeMore = tolower(subscribeMore);

    } while (subscribeMore == 'y');

    cout << "\n--- Subscription Plan Selection ---" << endl;
    platform.displaySubscriptionPlans();

    int planChoice;
    cout << "Select a subscription plan (press 1 for Basic, 2 for Premium): ";
    cin >> planChoice;
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 

    while (planChoice < 1 || planChoice > 2) {
        cout << "Invalid choice. Please select 1 or 2: ";
        cin >> planChoice;
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
    }

    switch (planChoice) {
        case 1:
            platform.applySubscriptionPlan(userName, "Basic");
            break;
        case 2:
            platform.applySubscriptionPlan(userName, "Premium");
            break;
    }

    // Display albums and songs of all subscribed artists
    cout << "\n--- Albums and Songs from Your Subscribed Artists ---" << endl;
    vector<string> subscribedArtists = user->getSubscribedArtists();
    map<int, string> songIndexMap; // Maps sequential number to song name
    int currentSongIndex = 1;

    if (subscribedArtists.empty()) {
        cout << "You are not subscribed to any artists yet." << endl;
    } else {
        for (unsigned int i = 0; i < subscribedArtists.size(); ++i) {
            string artistName = subscribedArtists[i];
            map<string, Artist*>::iterator ait = platform.artists.find(artistName);
            if (ait != platform.artists.end()) {
                Artist* artist = ait->second;
                cout << "\nArtist: " << artist->getName() << endl;
                vector<Album> albums = artist->getAlbums();
                if (albums.empty()) {
                    cout << "  No albums available." << endl;
                } else {
                    for (unsigned int j = 0; j < albums.size(); ++j) {
                        cout << "  - Album: " << albums[j].getTitle() << endl;
                        cout << "    Songs:" << endl;
                        const vector<string>& songs = albums[j].getSongs();
                        for (unsigned int k = 0; k < songs.size(); ++k) {
                            cout << "      " << currentSongIndex << ". " << songs[k] << endl;
                            songIndexMap[currentSongIndex] = songs[k];
                            currentSongIndex++;
                        }
                    }
                }
            }
        }
    }

    if (currentSongIndex > 1) {
        int selectedSongNumber;
        cout << "\nEnter the number of the song you wish to play: ";
        cin >> selectedSongNumber;
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 

        if (songIndexMap.count(selectedSongNumber)) {
            platform.playUserSong(userName, songIndexMap[selectedSongNumber]);
        } else {
            cout << "Invalid song number. Please try again." << endl;
        }
    } else {
        cout << "No songs available from your subscribed artists to play." << endl;
    }

    
    cout << "\n--- Simulating New Album Release ---" << endl;
    Album newAlbum("New Release", "Atif Aslam");
    newAlbum.addSong("Pehli Nazar Mein");
    platform.artistReleasesAlbum("Atif Aslam", newAlbum);

    return 0;
}


