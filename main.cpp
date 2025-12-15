#include<iostream>
#include<vector>
#include<ctime>
#include<algorithm>
#include<unordered_map>
#include<sstream>
#include<string>
#include<queue>
using namespace std;

string to_lower(string s){
    string ans = "";
    for(char c : s){
        ans+=tolower(c);
    }
    return ans;
}

class Node{
    public:
    int height;
    string content;
    Node* left;
    Node* right;
    time_t timestamp;
    
    Node(string content){
        this->content = content;
        left = NULL;
        right = NULL;
        height = 1;
        timestamp = time(0);
    }
    
};

class AVL_Tree {
    Node* root;

    int getHeight(Node* node) {
        if(!node) return 0;
        return node->height;
    }

    int getBalance(Node* node) {
        if(node) return getHeight(node->left) - getHeight(node->right) ; 
        return 0;
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T = x->right;
        x->right = y;
        y->left = T;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        return y;
    }

    Node* insert(Node* node,Node* newnd) {
        if (!node)
            return newnd;
        
        if ( newnd->timestamp < node->timestamp)
            node->left = insert(node->left, newnd);
        else
            node->right = insert(node->right,newnd);

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int bal = getBalance(node);

        if (bal > 1 && newnd->timestamp < node->left->timestamp)
            return rightRotate(node);
        if (bal < -1 && newnd->timestamp > node->right->timestamp)
            return leftRotate(node);
        if (bal > 1 && newnd->timestamp > node->left->timestamp) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (bal < -1 && newnd->timestamp < node->right->timestamp) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    void inorder(Node* node, vector<Node*>& rec) {
        if (!node) return;
        inorder(node->left, rec);
        rec.push_back(node);
        inorder(node->right, rec);
    }

    Node* search(Node* node, const string &content) {
        if (!node) return nullptr;
        if (node->content == content)
            return node;
        else if (content < node->content)
            return search(node->left, content);
        else
            return search(node->right, content);
    }

    void deleteTree(Node* root){
        if(!root) return;
        deleteTree(root->left);
        deleteTree(root->right);
        delete root;
    }

    public:
    AVL_Tree() {root = NULL;}
    ~AVL_Tree(){deleteTree(root);}

    void insert_main(string content) {
        Node* newnd = new Node(content);
        root = insert(root, newnd);
    }

    void Most_Recent(int N) {
        vector<Node*> rec;
        inorder(root, rec);
        if (rec.empty()) {
            cout << "No posts available.\n";
            return;
        }

        cout << "Posts available:\n";
        int total = rec.size();
        if (N < 0) N = total;

        for (int i = total - 1; i >= max(0, total - N); i--) {
            cout << "* Posted on " << ctime(&(rec[i]->timestamp))
                 << rec[i]->content << "\n\n";
        }
    }
};

class User_Content{
    string uname;
    vector<string> friends;
    AVL_Tree posts;
    public:
    
    User_Content(string user){this->uname = user;}
    
    string getUname(){return uname;}
    
    vector<string> getFriends(){return friends;}

    void addPost(string c){
        posts.insert_main(c);
    }
    
    void outputPosts(int N){
        posts.Most_Recent(N);
    }
    
    void def_outputPosts(){
        posts.Most_Recent(-1);
    }
    
    void addFriend(string fname){
        friends.push_back(fname);
    }
    
    void listFriends(){
        if(friends.empty()){
            cout<<"No friends available yet.\n";
            return;
        }
        vector<string> friends_sorted;
        for(auto &f : friends) friends_sorted.push_back(f);
        
        sort(friends_sorted.begin(),friends_sorted.end());
        cout<<uname<<"'s Friends list:\n";
        for(int i = 0;i<(int)friends_sorted.size();i++) cout<<i+1<<". "<<friends_sorted[i]<<'\n';
    }
};

class Social_Net{
    private:
    unordered_map<string,User_Content*> users;
    public:
    Social_Net(){}
    ~Social_Net(){
        for(auto &p : users){
            delete p.second;
        }
    }
    
    void addUser(string &uname){
        if(users.count(uname)){
            cout<<"User '"<<uname<<"' already exists.\n";
            return;
        }
        users[uname] = new User_Content(uname);
        cout<<"User '"<<uname<<"' added successfully.\n";
        
    }
    
    void addFriend(string &uname1,string &uname2){
        if(!users.count(uname1)||!users.count(uname2)){
            if(users.count(uname1)) cout<<"User '"<<uname2<<"' does not exist.\n";
            else if(users.count(uname2)) cout<<"User '"<<uname1<<"' does not exist.\n";
            else cout<<"Both these users do not exist.\n";
            return;
        }
        if(uname1==uname2){
            cout<<"Unable to add the same person to his own friend list.\n";
            return;
        }
        for(auto &f : users[uname1]->getFriends()){
            if(f==uname2){
                cout<<"They already exist as friends.\n";
                return;
            }
        }
        users[uname1]->addFriend(users[uname2]->getUname());
        users[uname2]->addFriend(users[uname1]->getUname());
        
        cout<<"The users '"<<uname1<<"' and '"<<uname2<<"' are added now as friends.\n";
    }
    
    void listFriends(string &uname){
        if(!users.count(uname)){
            cout<<"User not found.\n";
            return;
        }
        users[uname]->listFriends();
    }
    
    void addPost(string &uname,string &cont){
        if(!users.count(uname)){
            cout<<"User '"<<uname<<"' not found.\n";
            return;
        }
        users[uname]->addPost(cont);
        cout<<"'"<<uname<<"' posted a new post.\n";
    }
    
    void outputPosts(string &uname,int N){
        if(!users.count(uname)){
            cout<<"User not found.\n";
            return;
        }
        users[uname]->outputPosts(N);
    }
    
    void DOS(string &u1,string &u2){
        if(!users.count(u1) || !users.count(u2)){
            if(!users.count(u1)) {cout<<"User '"<<u1<<"' does not exist.\n";}
            if(!users.count(u2)) {cout<<"User '"<<u2<<"' does not exist.\n";}
            return;
        }
            if(u1==u2) {cout<<"Degrees of Separation is 0\n";return;}

        unordered_map<string,int> dist;
        queue<string> q;
        dist[u1] = 0;
        q.push(u1);

        while(!q.empty()){
            string curr = q.front();
            q.pop();
            for(auto n : users[curr]->getFriends()){
                
                if(!dist.count(n)){
                    dist[n] = dist[curr]+1;
                    q.push(n);
                    if(n==u2){
                        cout<<"Degrees of Separation between '"<<u1<<"' and '"<<u2<<"' is "<<dist[n]<<"\n";
                        return;
                    }
                }
            }
        }

        cout<<"-1\n";
    }
    
    void giveSuggestions(string u,int N){
        if(!users.count(u)){
            cout<<"User does not exist.\n";
            return;
        }
        User_Content* usr = users[u];
        if(usr->getFriends().empty()){
            cout<<"You have no friends yet to give suggestions.\n";
            return;
        }
        vector<string> friendsOfusr = usr->getFriends();
        unordered_map<string,int> mpp;
        for(auto & f: friendsOfusr){
            vector<string> fof = users[f]->getFriends();
            for(auto & fofo : fof){
                if(fofo==u) continue;
                bool flag = false;
                for(auto i : friendsOfusr){
                    if(i==fofo){flag = true;break;} 
                }
                if(flag) continue;
                mpp[fofo]++; 
            } 
        }
        if(mpp.empty()){
            cout<<"No mutual friends exist.\n";
            return;
        }
        vector<pair<int,string>> ans;
        for(auto p : mpp){
            ans.push_back({p.second,p.first});
        }
        sort(ans.begin(),ans.end(),[](auto &a,auto &b){
            if(a.first!=b.first) return a.first>b.first;
            return a.second<b.second;
        });
        cout<<"Friends that '"<< u <<"' might know:\n";
        if(N==-1){
            for(auto pair : ans){
                if(pair.first==1){
                    cout<<"* "<<pair.second<<" -  Has 1 mutual with this user.\n";
                    continue;
                }
                cout<<"* "<<pair.second<<" - Have "<<pair.first<<" mutuals with this user.\n";
            }
            return;
        }
        int counter = 0;
        for(auto pair : ans){
            if(counter>=N) break;
            if(pair.first==1){
                cout<<"* "<<pair.second<<" - Has 1 mutual with this user.\n";
                continue;
            }
            cout<<"* "<<pair.second<<" - Have "<<pair.first<<" mutuals with this user.\n";
            counter++;
        }
    }

};

int main() {
    Social_Net sn;
    cout << "Welcome to my SocialNet Simulator! You can manage users, friends, and posts here. Type 'help' for commands anytime when you need help with the syntax.\n";
    while(true){
        cout<<">> ";
        string command;
        getline(cin,command);
        stringstream ss(command);
        string cmd;ss>>cmd;
        cmd = to_lower(cmd);

        if(cmd=="add_user"){
            string username;
            while(ss>>username){
                if(username.empty()){
                    cout<<"-> ";
                    cout<<"Please give a valid username.\n";
                    break;
                }
                else{
                    cout<<"-> ";
                    username = to_lower(username);
                    sn.addUser(username);
                }
            }
        } 

        else if(cmd=="add_friend"){
            string u1,u2;
            ss>>u1;
            if(u1.empty()){
                cout<<"-> ";
                cout<<"Please give a valid username.\n";
                continue;
            }
            ss>>u2;
            if(u2.empty()){
                cout<<"-> ";
                cout<<"Please give a valid username.\n";
                continue;
            }
            u1 = to_lower(u1);
            u2 = to_lower(u2);
            cout<<"-> ";
            sn.addFriend(u1,u2);
        }
        
        else if(cmd=="add_post"){
            string username;ss>>username;
            if(username.empty()){
                cout<<"-> ";
                cout<<"Please give a valid username.\n";
                continue;
            }
            username = to_lower(username);
            string content;
            string s = "";
            while(ss>>content) s+=content+" ";
            s = s.substr(0,s.size()-1);
            cout<<"-> ";
            if(s.empty()){
                cout<<"No content for the post provided.\n";
                continue;
            }

            if(s.front()=='"' && s.back()=='"'){
                s = s.substr(1,s.size()-2);
                sn.addPost(username,s);
                continue;
            }
            else{
                cout<<"Please provide the content enclosed within double inverted commas.\n";
                continue;
            }
            
        }
        
        else if(cmd=="output_posts"){
            cout<<"-> ";
            string username;string N;
            ss>>username;
            username = to_lower(username);
            if(username.empty()){
                cout<<"Please give a valid username.\n";
                continue;
            }
            ss>>N;
            if(N.empty()){
                sn.outputPosts(username,-1);
                continue;
            }
            bool flag = true;
            if(N[0]=='-'){
                if(N!="-1"){
                    cout<<"Please provide a valid integer to fetch posts.\n";
                    continue;
                }
            }
            
            for(auto c : N){
                if(!isdigit(c) && c!='-'){
                    cout<<"Please give a valid integer to fetch posts.\n";
                    flag = false;
                    break;
                }
            }
            if(!flag) continue;
            int num = stoi(N);
            if(num>=-1){
                sn.outputPosts(username,num);
            }
            else{
                cout<<"Invalid value given as input for integer N to fetch posts or leave empty.\n";
                continue;
            }
        }
        
        else if(cmd=="list_friends"){
            string username;ss>>username;
            cout<<"-> ";
            if(username.empty()){
                cout<<"Please provide username whose friends are to be searched for.\n";
                continue;
            }
            username = to_lower(username);
            sn.listFriends(username);
        }
        
        else if (cmd=="dos" || cmd=="degrees_of_separation"){
            string u1,u2;
            ss>>u1>>u2;
            cout<<"-> ";
            if(u1.empty()){
                cout<<"Please provide username 1.\n";
                continue;
            }
            if(u2.empty()){
                cout<<"Please provide username 2 also.\n";
                continue;
            }
            u1 = to_lower(u1);
            u2 = to_lower(u2);
            sn.DOS(u1,u2);
        }
        
        else if (cmd == "suggest_friends") {
            string username;
            ss >> username;

            if (username.empty()) {
                cout << "-> Please give a valid username.\n";
                continue;
            }
            string N;ss>>N;
            if(N.empty()){
                username = to_lower(username);
                sn.giveSuggestions(username, -1);
                continue;
            }
            bool flag = true;
            for(char c : N){
                if(!isdigit(c)){
                    flag = false;
                    break;
                }
            }
            if(flag){
                int n = stoi(N);
                username = to_lower(username);
                cout << "-> ";
                sn.giveSuggestions(username, n);
            }
            else{
                cout<<"Please provide a valid input for number of suggestions to be made or leave it empty.\n";
                continue;
            }
        }

        else if(cmd=="help"){
            cout << "--- SocialNet Command List ---\n";
            cout << "* ADD_USER <username>                   : Creates one or more new user accounts.\n";
            cout << "* ADD_FRIEND <user1> <user2>            : Creates a friendship between two users.\n";
            cout << "* ADD_POST <user> <content>             : Adds a new post to a user's profile.\n";
            cout << "* LIST_FRIENDS <username>               : Lists all friends of a specific user.\n";
            cout << "* OUTPUT_POSTS <user> [N]               : Shows the N most recent posts for a user.\n";
            cout << "* SUGGEST_FRIENDS <user> [N]            : Suggests N new friends for a user.\n";
            cout << "* DEGREES_OF_SEPARATION <user1> <user2> : Calculates degrees of separation between two users.\n";
            cout << "* EXIT                                  : Quits the SocialNet simulator.\n";
        }

        else if(cmd=="exit"){
            cout << "Exiting SocialNet... Goodbye!\n";
            break;
        }
        
        else{
            cout<<"-> ";
            cout<<"Invalid command '"<<cmd<<"'.\n";
            continue;
            }
        }
}