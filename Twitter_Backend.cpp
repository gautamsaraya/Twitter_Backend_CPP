#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <ctime>

using namespace std;

struct Tweet
{
    int ID;
    string author;
    string content;
    time_t createTimestamp;
    int likeCount = 0;
    int commentCount = 0;
};

struct Message
{
    int ID;
    string content;
    string sender;
    string receiver;
    time_t createTimestamp;
};

struct Comment
{
    int ID;
    int tweetId;
    string author;
    string content;
    time_t createTimestamp;
};

class TweetService
{
private:
    int tweetId = 0;
    int messageId = 0;
    int commentId = 0;

    unordered_map<int, Tweet> tweets;
    unordered_map<string, vector<int>> tweetsOf;
    unordered_map<string, vector<Message>> conversations;
    unordered_map<string, unordered_set<string>> operators;
    unordered_map<string, unordered_set<string>> following;
    unordered_map<int, vector<Comment>> tweetComments;
    unordered_map<int, unordered_set<string>> likes;

public:
    void tweet(const string &from, const string &content)
    {
        if (content.empty())
        {
            cout << "Tweet content cannot be empty." << endl;
            return;
        }
        Tweet newTweet = {tweetId, from, content, time(0), 0, 0};
        tweets[tweetId] = newTweet;
        tweetsOf[from].push_back(tweetId);
        cout << "Tweet created with ID: " << tweetId << endl;
        tweetId++;
    }

    void sendMessage(const string &from, const string &to, const string &content)
    {
        if (from == to)
        {
            cout << "Cannot send message to self." << endl;
            return;
        }
        if (content.empty())
        {
            cout << "Message content cannot be empty." << endl;
            return;
        }
        Message msg = {messageId, content, from, to, time(0)};
        conversations[from].push_back(msg);
        conversations[to].push_back(msg);
        cout << "Message sent with ID: " << messageId << endl;
        messageId++;
    }

    void likeTweet(const string &user, int tweetId)
    {
        if (!tweets.count(tweetId))
        {
            cout << "Tweet does not exist." << endl;
            return;
        }
        if (likes[tweetId].count(user))
        {
            cout << "You have already liked this tweet." << endl;
            return;
        }
        likes[tweetId].insert(user);
        tweets[tweetId].likeCount++;
        cout << "Liked tweet ID: " << tweetId << endl;
    }

    void commentOnTweet(const string &user, int tweetId, const string &content)
    {
        if (!tweets.count(tweetId))
        {
            cout << "Tweet does not exist." << endl;
            return;
        }
        if (content.empty())
        {
            cout << "Comment cannot be empty." << endl;
            return;
        }
        Comment comment = {commentId, tweetId, user, content, time(0)};
        tweetComments[tweetId].push_back(comment);
        tweets[tweetId].commentCount++;
        cout << "Comment added with ID: " << commentId << endl;
        commentId++;
    }

    void follow(const string &follower, const string &followed)
    {
        if (follower == followed)
        {
            cout << "Cannot follow yourself." << endl;
            return;
        }
        if (!following[follower].insert(followed).second)
        {
            cout << "Already following." << endl;
            return;
        }
        cout << follower << " is now following " << followed << endl;
    }

    void getLatestTweets(int count)
    {
        if (count <= 0 || count > tweetId)
        {
            cout << "Invalid tweet count." << endl;
            return;
        }
        for (int i = tweetId - count; i < tweetId; ++i)
        {
            displayTweet(tweets[i]);
        }
    }

    void getLatestTweetsOf(const string &user, int count)
    {
        if (!tweetsOf.count(user) || count <= 0 || count > tweetsOf[user].size())
        {
            cout << "Invalid request." << endl;
            return;
        }
        auto &vec = tweetsOf[user];
        for (int i = vec.size() - count; i < vec.size(); ++i)
        {
            displayTweet(tweets[vec[i]]);
        }
    }

    void getTweetComments(int tweetId, int count)
    {
        if (!tweets.count(tweetId) || count <= 0 || count > tweetComments[tweetId].size())
        {
            cout << "Invalid comment count." << endl;
            return;
        }
        auto &vec = tweetComments[tweetId];
        for (int i = vec.size() - count; i < vec.size(); ++i)
        {
            displayComment(vec[i]);
        }
    }

private:
    void displayTweet(const Tweet &t)
    {
        cout << "Tweet ID: " << t.ID << " | Author: " << t.author << " | Content: " << t.content
             << " | Likes: " << t.likeCount << " | Comments: " << t.commentCount
             << " | Time: " << ctime(&t.createTimestamp);
    }

    void displayComment(const Comment &c)
    {
        cout << "Comment ID: " << c.ID << " | Author: " << c.author << " | Content: " << c.content
             << " | Time: " << ctime(&c.createTimestamp);
    }
};

int main()
{
    TweetService service;
    int choice;

    while (true)
    {
        cout << "\n---- Twitter Console Menu ----\n";
        cout << "1. Post Tweet\n";
        cout << "2. Send Message\n";
        cout << "3. Like Tweet\n";
        cout << "4. Comment on Tweet\n";
        cout << "5. Follow User\n";
        cout << "6. View Latest Tweets\n";
        cout << "7. View User's Tweets\n";
        cout << "8. View Tweet Comments\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        cin.ignore(); // Flush newline

        if (choice == 1)
        {
            string user, content;
            cout << "Username: ";
            getline(cin, user);
            cout << "Content: ";
            getline(cin, content);
            service.tweet(user, content);
        }
        else if (choice == 2)
        {
            string from, to, content;
            cout << "From: ";
            getline(cin, from);
            cout << "To: ";
            getline(cin, to);
            cout << "Content: ";
            getline(cin, content);
            service.sendMessage(from, to, content);
        }
        else if (choice == 3)
        {
            string user;
            int id;
            cout << "Username: ";
            getline(cin, user);
            cout << "Tweet ID: ";
            cin >> id;
            cin.ignore();
            service.likeTweet(user, id);
        }
        else if (choice == 4)
        {
            string user, content;
            int id;
            cout << "Username: ";
            getline(cin, user);
            cout << "Tweet ID: ";
            cin >> id;
            cin.ignore();
            cout << "Comment: ";
            getline(cin, content);
            service.commentOnTweet(user, id, content);
        }
        else if (choice == 5)
        {
            string follower, followed;
            cout << "Your username: ";
            getline(cin, follower);
            cout << "Follow whom? ";
            getline(cin, followed);
            service.follow(follower, followed);
        }
        else if (choice == 6)
        {
            int count;
            cout << "How many tweets to show? ";
            cin >> count;
            service.getLatestTweets(count);
        }
        else if (choice == 7)
        {
            string user;
            int count;
            cin.ignore();
            cout << "Username: ";
            getline(cin, user);
            cout << "How many tweets to show? ";
            cin >> count;
            service.getLatestTweetsOf(user, count);
        }
        else if (choice == 8)
        {
            int id, count;
            cout << "Tweet ID: ";
            cin >> id;
            cout << "How many comments to show? ";
            cin >> count;
            service.getTweetComments(id, count);
        }
        else if (choice == 9)
        {
            break;
        }
        else
        {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
