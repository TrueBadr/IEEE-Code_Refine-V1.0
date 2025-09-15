#include <bits/stdc++.h>
using namespace std;

class IEEEMDB
{
    // users
    vector<string> user_names;
    vector<string> user_emails;
    // movies
    vector<string> movie_titles;
    vector<string> movie_descriptions;
    vector<string> movie_genres;
    // reviews
    vector<int> review_user_id;
    vector<int> review_movie_id;
    vector<int> review_rating;
    vector<string> review_text;
    vector<vector<int>> movie_to_reviews;
    // lists
    vector<int> list_owner;
    vector<string> list_title;
    vector<vector<int>> list_movies;
    vector<vector<int>> follows;
public:
    // ---- Users ----
    int createUser( string name, string email)
    {
        user_names.push_back(name);
        user_emails.push_back(email);
        follows.emplace_back();
        return (int)user_names.size();
    }
    bool existsUser(int uid)
    {
        return uid >= 1 && uid<= (int)user_names.size();
    }
    // ---- Movies ----
    int addMovie(string title,string desc,string genre)
    {
        movie_titles.push_back(title);
        movie_descriptions.push_back(desc);
        movie_genres.push_back(genre);
        movie_to_reviews.emplace_back();
        return (int)movie_titles.size();
    }
    bool existsMovie(int mid)
    {
        return mid >= 1 && mid<= (int)movie_titles.size();
    }
    void printMovie(int mid)
    {
        if (!existsMovie(mid))
        {
            cout << "Movie " << mid << " not found\n";
            return;
        }
        int idx = mid - 1;
        cout << "Movie " << mid << " | " << movie_titles[idx]
             << " (" << movie_genres[idx] << ")\n  " << movie_descriptions[idx] << endl;
    }
    // ---- Reviews ----
    int addReview(int user_id, int movie_id, int rating,  string text)
    {
        if (!existsUser(user_id) || !existsMovie(movie_id)) return -1;
        review_user_id.push_back(user_id);
        review_movie_id.push_back(movie_id);
        review_rating.push_back(rating);
        review_text.push_back(text);
        int rid = (int)review_user_id.size();
        movie_to_reviews[movie_id - 1].push_back(rid);
        return rid;
    }
    void printReviewsForMovie(int movie_id)
    {
        if (!existsMovie(movie_id))
        {
            cout << "Movie not found\n";
            return;
        }
        auto vec = movie_to_reviews[movie_id - 1];
        if (vec.empty())
        {
            cout << "No reviews for movie " << movie_id << "\n";
            return;
        }
        for (int rid : vec)
        {
            int idx = rid - 1;
            int uid = review_user_id[idx];
            int rating = review_rating[idx];
            const string &txt = review_text[idx];
            string uname = existsUser(uid) ? user_names[uid - 1] : ("user#" + to_string(uid));
            cout << "Review " << rid << " by " << uname << " rating=" << rating
                 << " text=\"" << txt << "\"\n";
        }
    }
    // ---- Lists ----
    int createList(int owner_user_id,  string title)
    {
        if (!existsUser(owner_user_id)) return -1;
        list_owner.push_back(owner_user_id);
        list_title.push_back(title);
        list_movies.emplace_back();
        return (int)list_owner.size();
    }

    bool addMovieToList(int list_id, int movie_id)
    {
        if (list_id < 1 || list_id > (int)list_owner.size()) return false;
        if (!existsMovie(movie_id)) return false;
        auto &vec = list_movies[list_id - 1];
        if (find(vec.begin(), vec.end(), movie_id) == vec.end()) vec.push_back(movie_id);
        return true;
    }
    void printListsForUser(int user_id)
    {
        if (!existsUser(user_id)) { cout << "User not found\n"; return; }
        bool any = false;
        for (int i = 0; i < (int)list_owner.size(); ++i)
        {
            if (list_owner[i] == user_id)
            {
                any = true;
                cout << "List " << (i+1) << " | " << list_title[i] << " movies:";
                for (int mid : list_movies[i]) cout << " " << mid;
                cout << "\n";
            }
        }
        if (!any) cout << "No lists for user " << user_id << "\n";
    }

    // ---- Social: add follow function (new) ----
    bool follow(int user_id, int friend_id)
    {
        if (!existsUser(user_id) || !existsUser(friend_id) || user_id == friend_id) return false;
        auto &vec = follows[user_id - 1];
        if (find(vec.begin(), vec.end(), friend_id) == vec.end()) vec.push_back(friend_id);
        return true;
    }

    void printFriends(int user_id)
    {
        if (!existsUser(user_id)) { cout << "User not found\n"; return; }
        const auto &vec = follows[user_id - 1];
        if (vec.empty()) { cout << "User " << user_id << " follows no one\n"; return; }
        cout << "User " << user_id << " follows:";
        for (int f : vec) cout << " " << f;
        cout <<endl<<endl<<endl;
    }
};

int main() {
    IEEEMDB app;
    int U1 = app.createUser("Badr", "Badr@example.com");
    int U2   = app.createUser("Ahmed", "ahmed@example.com");
    int m1 = app.addMovie("Collage", "FCI_ZU movie", "Horror");
    int m2 = app.addMovie("ICPC Zagazig", "Problems Solving", "Adventure");
    app.addReview(U1, m1, 5, "Hate it !");
    app.addReview(U2, m1, 4, "it scares me");
    int L1 = app.createList(U1, "Alice's Top");
    app.addMovieToList(L1, m1);
    app.addMovieToList(L1, m2);
    app.follow(U2, U1);
    cout << "=== Movie ===\n";
    app.printMovie(m1);
    cout << "\n=== Reviews ===\n";
    app.printReviewsForMovie(m1);
    cout << "\n=== Lists for Alice ===\n";
    app.printListsForUser(U2);
    cout << "\n=== Bob's friends (following) ===\n";
    app.printFriends(U1);
    cout<<"next time i will participate with a team";
    return 0;
}
