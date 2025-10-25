# Subscribe-Content-categories
Designing a system that allows users to subscribe to different content categories (e.g. music, movies, and podcasts) with different subscription plan.

Main Features of the project:
1. User Subscription to Different Content Categories (Subscription Plans)
The system enables users to subscribe to various content categories (currently music) through
different subscription plans. Each plan offers distinct benefits, primarily affecting the quality
ofcontent playback.
2. Receiving Notifications for Subscribed Artists
Users have the ability to subscribe to specific artists and receive immediate notifications when
those artists release new albums or content updates.
3. User Song Playback with Quality Variation
Users can play songs, and the quality of the playback is dynamically determined by their active
subscription plan, providing a tailored audio experience.
4. Artist Management
The platform provides functionality to add and manage artists, allowing for the registration of
content creators within the system. This includes adding new artists and associating released
albums with their profiles.
5. User Management
The system includes capabilities for creating and managing user accounts, which are essential
for users to interact with the platform's features. Users are uniquely identified by their names.
6. Content Release Mechanism
Artists can release new content (albums with songs), triggering automatic notifications to their
subscribers. This process involves creating albums, adding songs to them, and then formally
releasing the album on the platform.
7. Dynamic Playback Strategy
The system dynamically adjusts the content playback experience (e.g., quality) based on the
user's current subscription plan. This ensures that content is delivered according to the chosen
tier, with the playback strategy being assigned and updated whenever a user changes their
subscription plan.

EMPLOYMENT OF OOP PILLARS:
1. Encapsulation:
Bundling Data and Methods: Each class (e.g., Album, User, Artist, MusicPlatform)
encapsulates its data (attributes) and the methods that operate on that data. For example, the

Album class holds title, songs, and artistName as private members, and provides public
methods like getTitle() and addSong() to interact with them. This hides the internal
representation from outside access.
Access Control: The use of private and public access specifiers enforces encapsulation.
Private members can only be accessed by methods within the same class, ensuring data integrity
and controlled modification.

2. Abstraction:
Hiding Complexity:*The PlayStrategy and SubscriptionPlan classes are good examples of
abstraction. They define an interface (e.g., play() for PlayStrategy, getPrice() and
createPlayStrategy() for SubscriptionPlan) without revealing the underlying implementation
details. Users of these classes only need to know what they do, not how they do it.
Abstract Base Classes: PlayStrategy and SubscriptionPlan are abstract base classes with
pure virtual functions, meaning they cannot be instantiated directly. They serve as blueprints for
concrete strategies and plans, enforcing a common interface.

3. Inheritance:
Code Reusability and Specialization:
BasicPlayStrategy and PremiumPlayStrategy inherit from PlayStrategy. They reuse the
PlayStrategy interface but provide their own specialized implementations of the play() method.
BasicSubscription and PremiumSubscription inherit from SubscriptionPlan, providing
distinct implementations for pricing and strategy creation.
"Is-a" Relationship:* This design reflects "is-a" relationships: a BasicPlayStrategy is a
PlayStrategy, and a PremiumSubscription is a SubscriptionPlan.

4. Polymorphism:
Runtime Behavior:: Polymorphism (meaning "many forms") is evident in how PlayStrategy
and SubscriptionPlan are used.
* In the User class, playStrategy is a pointer to PlayStrategy. When user-
>playSong(song) is called, the actual play() method executed depends on the type of
PlayStrategy object pointed to at runtime (either BasicPlayStrategy or
PremiumPlayStrategy). This is dynamic polymorphism.

Similarly, in MusicPlatform::applySubscriptionPlan, plans[i]->createPlayStrategy()
will call the appropriate createPlayStrategy() method based on the concrete SubscriptionPlan
object.
Virtual Functions: The virtual keyword in the base classes (PlayStrategy and
SubscriptionPlan) enables runtime polymorphism. It ensures that the correct overridden method
is called based on the actual object type, not the pointer type.

Design Patterns:
Strategy Pattern: The PlayStrategy hierarchy is a classic example of the Strategy pattern,
allowing the playback behavior (basic vs. premium) to be swapped at runtime.
Observer Pattern:The Artist (subject) and User (observer) classes implement the Observer
pattern. When an Artist releases a new Album, all subscribed `User`s are automatically notified.

STEPS OF SOLUTION:

Step 1: Define the Classes and Their Attributes
The code defines several classes, including:

- PlayStrategy: An abstract class representing different play strategies (Basic and Premium).
- Observer: An abstract class representing observers (users) who will be notified about new
album releases.
- Album: A class representing an album with attributes like title, songs, and artist name.
- User: A class representing a user with attributes like name, subscribed artists, and play strategy.
- Artist: A class representing an artist with attributes like name, subscribers, and albums.
- SubscriptionPlan: An abstract class representing different subscription plans (Basic and
Premium).
- MusicPlatform: A class managing artists, users, and subscription plans.

Step 2: Implement the Strategy Pattern
The PlayStrategy class and its subclasses (BasicPlayStrategy and PremiumPlayStrategy)
implement the Strategy pattern. This allows users to have different play strategies based on their
subscription plan.

Step 3: Implement the Observer Pattern
The Observer class and the User class implement the Observer pattern. This enables users to be
notified when an artist releases a new album.

Step 4: Manage User Subscriptions and Album Releases
The MusicPlatform class manages user subscriptions and album releases. It allows users to
subscribe to artists and receive notifications when the artist releases a new album.

Step 5: Implement Song Playback

The MusicPlatform class also manages song playback. It checks if a user is subscribed to the
artist of the song they want to play and plays the song accordingly.

Step 6: Handle User Input and Interactions
The main function demonstrates how users can interact with the music platform. It allows users
to:

- Subscribe to artists
- Select a subscription plan
- Play songs from subscribed artists
- Receive notifications about new album releases

Step 7: Simulate New Album Release
The code simulates a new album release by an artist and notifies subscribed users

LIMITATIONS OF APPLIED APPROACH:

1. Data Persistence: The code does not persist data across different runs of the program. All
data, including user subscriptions and artist albums, is lost when the program terminates. A
database or file-based storage system would be needed to persist data.

2. Error Handling: The code lacks robust error handling mechanisms. For example, it does not
check for null pointer exceptions when retrieving users or artists from maps.

3. User Authentication: The code does not implement user authentication. Any user can access
and modify any other user's subscriptions and settings.

4. Song and Album Management: The code does not provide a way to remove songs or albums
from an artist's discography.

5. Subscription Plan Limitations: The code does not enforce any limitations on the Basic
subscription plan, such as limited song skips or lower quality audio.

6. Artist Management: The code does not provide a way to remove artists from the platform.

7. Song Artist Mapping: The code uses a simple map to store song-artist relationships. This
might lead to issues if multiple artists have the same song title.

8. Memory Management: The code uses raw pointers and manual memory management
through new and delete. This can lead to memory leaks if not handled properly.

9. Scalability: The code is designed for a small-scale music streaming platform. It might not
scale well for a large number of users, artists, and songs.

10. User Experience: The code provides a basic command-line interface. A more user-friendly
interface, such as a graphical user interface (GUI) or web interface, might be more suitable for a
music streaming platform

ADVANTAGES OF APPLIED APPROACH:
1. Modularity: The code is modular, with each class having a specific responsibility. This makes
it easier to maintain, modify, and extend the code.

2. Reusability: The use of design patterns like Strategy and Observer makes the code reusable.
The Strategy pattern allows for different play strategies to be used interchangeably, while the
Observer pattern enables multiple users to be notified about new album releases.

3. Flexibility: The code is flexible, allowing for easy addition of new features and functionality.
For example, new subscription plans or play strategies can be added without modifying the
existing code.

4. Decoupling: The Observer pattern helps to decouple the Artist class from the User class,
making it easier to modify or replace either class without affecting the other.

5. Encapsulation: The code encapsulates data and behavior within classes, making it easier to
modify or extend the code without affecting other parts of the system.

6. Easier Maintenance: The use of design patterns and modular code makes it easier to maintain
and modify the code over time.

7. Improved Scalability: The code is designed to scale well, with the ability to handle a large
number of users, artists, and songs.

8. Better Error Handling: Although the code does not have robust error handling, the modular
design makes it easier to add error handling mechanisms in the future.

9. Separation of Concerns: The code separates concerns between different classes, making it
easier to understand and maintain the code.

10. Easier Extension: The code is designed to be extensible, making it easier to add new
features and functionality in the future
