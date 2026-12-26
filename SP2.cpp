    #include <iostream>
    #include <vector>
    #include <algorithm>
    #include <sstream>
    #include <string>


    using namespace std;
    bool pqsort(vector<int> i, vector<int> j){
        return i[1] < j[1];
    }
    vector<vector<int>> edge2matrix(vector<vector<int>> *edge,int nodes){
        int size = edge->size();
        vector<vector<int>> mat;

        for(int i=0;i<nodes;i++){
            vector <int> temp;

            for(int z=0;z<nodes;z++){
                temp.push_back(-1);
            }

            for(int j=0;j<size;j++){
                if((*edge)[j][0] == i){ 
                    temp[(*edge)[j][1]] = 1;
                }
            }
            mat.push_back(temp);
        }
        return mat;
    }
    vector<vector<int>> djik(vector<vector<int>> adjmat, int start = 0){
        vector <vector <int>> pq;
        vector<int> currnode;
        vector< vector<int> > st;

        for(int i = 0; i < adjmat.size(); i++){
            pq.push_back({i,999});
            st.push_back({999,-1});
        }
        //Initialize visisted vector
        vector<int> visited;
        bool all_visited = false;
        for(int i = 0; i < adjmat.size(); i++){
            visited.push_back(0);
        }

        // Starting
        st[start][0] = 0;
        st[start][1] = start;
        visited[start] = 1;

        pq[start][1] = 0;
        sort(pq.begin(),pq.end(),pqsort);

        while(pq.empty() != true){
            int c_n;
            c_n = pq[0][0];

            //cout << c_n << endl;

            visited[c_n] = 1; // Current Node is now visited.
            pq.erase(pq.begin()); // Pop

            for(int i=0; i<adjmat.size();i++){
                if(visited[i] == 0 && adjmat[c_n][i] != -1){
                    int a = adjmat[c_n][i] + st[c_n][0];
                    if(a < st[i][0]){
                        st[i][0] = a;
                        st[i][1] = c_n;
                    }
                }
            }
            pq.clear();
            for(int i = 0; i < adjmat.size(); i++){
                if (!visited[i]){
                    pq.push_back({i, st[i][0]});
                }
            }
            sort(pq.begin(), pq.end(), pqsort);
        }
        return st;
    }
    void printst(vector< vector<int> > v2d, string info = "default"){
        //cout << info << endl;
        for(int i = 0; i < v2d.size(); i ++){
            cout << i <<"||";
            for(int j = 0; j < v2d[i].size(); j++){
                cout <<v2d[i][j]<<"|";
            }
            cout <<endl;
        }
        cout <<"|||||||||||||"<<endl;
    }
    string trim(const string& s) {
    auto start = s.begin();
    while (start != s.end() && isspace(*start)) ++start;
    auto end = s.end();
    do { --end; } while (distance(start, end) > 0 && isspace(*end));
    return string(start, end + 1);
}
    vector<string> sepainputter(const string& str) {
    vector<string> result;
    stringstream ss(str);
    string item;
    while (getline(ss, item, ',')) {
        result.push_back(trim(item));
    }
    return result;
}
    
    int main(){
        string input;
        int x_board;
        int y_board;
        int x_piece;
        int y_piece;
        string piece;
        bool shit;
        getline(cin,input);
        vector<string> sepa_input = sepainputter(input);
        vector<vector<int>> board;
        x_board = stoi(sepa_input[0]);
        y_board = stoi(sepa_input[1]);
        x_piece = stoi(sepa_input[2]);
        y_piece = stoi(sepa_input[3]);
        piece = sepa_input[4];
        if(sepa_input[5] == "True"){
            shit = true;
        } else{
            shit = false;
        }
        for(int i=0;i<y_board;i++){
            vector<int> row;
            for(int j=0;j<x_board;j++){
                row.push_back(-1); // Indicating Connection
            }
            board.push_back(row);
        }
        vector<vector<int>> moveboard;
        moveboard = board;
        int mody;
        mody = (y_board - y_piece - 1);
        vector<vector<int>> poss_paths;
        if(piece == "pawn"){
            // Rules of Movement: All directions.
            int xpos = x_piece;
            int ypos = mody;
            int nodes = (x_board*y_board) ;
            vector<vector<int>> edgelist;
            for(int i=0;i<nodes;i++){
                //cout << i << endl;
                int tranx = i%x_board;
                int trany = i/x_board;
                // Vertical Neighbors must be within the y-values. (POSSIBLE USECASE ROOK)
                if((trany+1) < y_board){
                    edgelist.push_back({i+x_board,i,1}); // INVERTED
                }
            }
            // Inserting the teleporation
            if(shit == true){
                // Upper left. Based on up-left start.
                int uln;
                uln = (x_board) + 1;
                // Lower right;
                int lrn;
                lrn = nodes - x_board -2;
                edgelist.push_back({uln,lrn,1});
                edgelist.push_back({lrn,uln,1});
            }
            vector<vector<int>> adjmat = edge2matrix(&edgelist,nodes);
            /*cout << edgelist.size() << endl;
            for(int i=0;i<edgelist.size();i++){
                cout << "<" << edgelist[i][0] << "," << edgelist[i][1] << ">" << endl;
            }
            for(int i=0;i<adjmat.size();i++){
                for(int j=0;j<adjmat[0].size();j++){
                    cout << adjmat[i][j] << " | ";
                }
                cout << "" << endl;
            }*/

            int s_node = (ypos*x_board) + xpos;
            vector<vector<int>> djiked = djik(adjmat,s_node);
            //printst(djiked);
            for(int i=0; i<djiked.size();i++){
                //djik[i][0]
                int x = i%x_board;
                int y = i/x_board;
                moveboard[y][x] = djiked[i][0];
            }
            // Milestone 2 Solution would involve just making an edge between the two teleporation points.
        }else if(piece == "king"){
            // Rules of Movement: All directions.
            int xpos = x_piece;
            int ypos = mody;
            int nodes = (x_board*y_board) ;
            vector<vector<int>> edgelist;
            for(int i=0;i<nodes;i++){
                //cout << i << endl;
                int tranx = i%x_board;
                int trany = i/x_board;
                // Horizontal neighbors must be within the x-values. (POSSIBLE USE CASE ROOK)
                if((tranx-1) >= 0){
                    edgelist.push_back({i,i-1,1});
                }
                if((tranx+1) < x_board){
                    edgelist.push_back({i,i+1,1});
                }
                // Vertical Neighbors must be within the y-values. (POSSIBLE USECASE ROOK)
                if((trany-1) >= 0){
                    edgelist.push_back({i,i-x_board,1});
                }
                if((trany+1) < y_board){
                    edgelist.push_back({i,i+x_board,1});
                }
                // Diagonal Neighbors
                // Up
                if((trany+1) < y_board && (tranx-1) >= 0){
                    edgelist.push_back({i,i+x_board-1,1});
                }
                if((trany+1) < y_board && (tranx+1) < x_board){
                    edgelist.push_back({i,i+x_board+1,1});
                }
                // Down
                if((trany-1) >=0 && (tranx-1) >= 0){
                    edgelist.push_back({i,i-x_board-1,1});
                }
                if((trany-1) >=0 && (tranx+1) < x_board){
                    edgelist.push_back({i,i-x_board+1,1});
                }
            }
            if(shit == true){
                // Upper left. Based on up-left start.
                int uln;
                uln = (x_board) + 1;
                // Lower right;
                int lrn;
                lrn = nodes - x_board -2;
                edgelist.push_back({uln,lrn,1});
                edgelist.push_back({lrn,uln,1});
            }
            vector<vector<int>> adjmat = edge2matrix(&edgelist,nodes);
            int s_node = (ypos*x_board) + xpos;
            vector<vector<int>> djiked = djik(adjmat,s_node);
            //printst(djiked);
            for(int i=0; i<djiked.size();i++){
                //djik[i][0]
                int x = i%x_board;
                int y = i/x_board;
                moveboard[y][x] = djiked[i][0];
            }
            // Milestone 2 Solution would involve just making an edge between the two teleporation points.
        }else if(piece == "rook"){
            // Rules of Movement: Vertical and Horizontal
            int xpos = x_piece;
            int ypos = mody;
            int nodes = (x_board*y_board) ;
            vector<vector<int>> edgelist;
            for(int i=0;i<nodes;i++){
                int tranx = i%x_board;
                int trany = i/x_board;
                // All horizontal neighbors are visitable, essentially it is connected to all of its horizontal neighbors.
                // Connecting to neighbors to his left.
                int tempx;
                tempx = tranx;
                while(tempx>0){
                    int l_node = trany*x_board + tempx -1;
                    edgelist.push_back({i,l_node,1});
                    tempx--;
                }
                tempx = tranx; 
                while(tempx<x_board-1){
                    int r_node = trany*x_board + tempx + 1;
                    edgelist.push_back({i,r_node,1});
                    tempx++;
                }
                // All vertical neighbors are visitable, essentially it is connected to all of its vertical neighbors.
                tempx = tranx;
                int tempy;
                tempy = trany;
                while(tempy>0){
                    int u_node = (tempy-1)*x_board + tranx;
                    edgelist.push_back({i,u_node,1});
                    tempy--;
                }
                tempy = trany;
                while(tempy<y_board-1){
                    int  d_node = (tempy+1)*x_board + tranx;
                    edgelist.push_back({i,d_node,1});
                    tempy++;
                }
                tempy = trany;                  
            }
            /*cout << edgelist.size() << endl;
            for(int i=0;i<edgelist.size();i++){
                cout << "<" << edgelist[i][0] << "," << edgelist[i][1] << ">" << endl;
            }*/
            if(shit == true){
                // Upper left. Based on up-left start.
                int uln;
                uln = (x_board) + 1;
                // Lower right;
                int lrn;
                lrn = nodes - x_board -2;
                edgelist.push_back({uln,lrn,1});
                edgelist.push_back({lrn,uln,1});
            }
            vector<vector<int>> adjmat = edge2matrix(&edgelist,nodes);
            int s_node = (ypos*x_board) + xpos;
            vector<vector<int>> djiked = djik(adjmat,s_node);
            //printst(djiked);
            for(int i=0; i<djiked.size();i++){
                //djik[i][0]
                int x = i%x_board;
                int y = i/x_board;
                moveboard[y][x] = djiked[i][0];
            }
        }else if(piece == "bishop"){
            // Rules of Movement: Diagonal
            int xpos = x_piece;
            int ypos = mody;
            int nodes = (x_board*y_board);
            vector<vector<int>> edgelist;
            for(int i=0;i<nodes;i++){
                int tranx = i%x_board;
                int trany = i/x_board;
                // Diagonal Neighbors
                // UpLR
                int tempx = tranx;
                int tempy = trany;
                while(tempy>0 && tempx>0){
                    tempx--;
                    tempy--;
                    int ul_node = (tempy)*x_board + tempx;
                    edgelist.push_back({i,ul_node,1});
                }
                tempx = tranx;
                tempy = trany;
                while(tempy>0 && tempx<x_board-1){
                    tempx++;
                    tempy--;          
                    int ur_node = (tempy)*x_board + tempx;    
                    edgelist.push_back({i,ur_node,1});      
                }
                // DownLR
                tempx = tranx;
                tempy = trany;
                while(tempy<y_board-1 && tempx>0){
                    tempx--;
                    tempy++;
                    int dl_node = (tempy)*x_board + tempx;
                    edgelist.push_back({i,dl_node,1});
                }
                tempx = tranx;
                tempy = trany;
                while(tempy<y_board-1 && tempx<x_board-1){
                    tempx++;
                    tempy++;
                    int dr_node = (tempy)*x_board + tempx;
                    edgelist.push_back({i,dr_node,1});
                }
            }
            if(shit == true){
                // Upper left. Based on up-left start.
                int uln;
                uln = (x_board) + 1;
                // Lower right;
                int lrn;
                lrn = nodes - x_board -2;
                edgelist.push_back({uln,lrn,1});
                edgelist.push_back({lrn,uln,1});
            }
            vector<vector<int>> adjmat = edge2matrix(&edgelist,nodes);
            int s_node = (ypos*x_board) + xpos;
            vector<vector<int>> djiked = djik(adjmat,s_node);
            //printst(djiked);
            for(int i=0; i<djiked.size();i++){
                //djik[i][0]
                int x = i%x_board;
                int y = i/x_board;
                moveboard[y][x] = djiked[i][0];
            }
        }else if(piece == "queen"){
            //Bishop and Rook
            int xpos = x_piece;
            int ypos = mody;
            int nodes = (x_board*y_board);
            vector<vector<int>> edgelist;
            for(int i=0;i<nodes;i++){
                int tranx = i%x_board;
                int trany = i/x_board;
                int tempx = tranx;
                int tempy = trany;

                while(tempy>0 && tempx>0){
                    tempx--;
                    tempy--;
                    int ul_node = (tempy)*x_board + tempx;
                    edgelist.push_back({i,ul_node,1});
                }
                tempx = tranx;
                tempy = trany;
                while(tempy>0 && tempx<x_board-1){
                    tempx++;
                    tempy--;          
                    int ur_node = (tempy)*x_board + tempx;    
                    edgelist.push_back({i,ur_node,1});      
                }
                // DownLR
                tempx = tranx;
                tempy = trany;
                while(tempy<y_board-1 && tempx>0){
                    tempx--;
                    tempy++;
                    int dl_node = (tempy)*x_board + tempx;
                    edgelist.push_back({i,dl_node,1});
                }
                tempx = tranx;
                tempy = trany;
                while(tempy<y_board-1 && tempx<x_board-1){
                    tempx++;
                    tempy++;
                    int dr_node = (tempy)*x_board + tempx;
                    edgelist.push_back({i,dr_node,1});
                }
                tempx = tranx;
                tempy = trany;
                while(tempx>0){
                    int l_node = trany*x_board + tempx -1;
                    edgelist.push_back({i,l_node,1});
                    tempx--;
                }
                tempx = tranx;
                tempy = trany;
                while(tempx<x_board-1){
                    int r_node = trany*x_board + tempx + 1;
                    edgelist.push_back({i,r_node,1});
                    tempx++;
                }
                // All vertical neighbors are visitable, essentially it is connected to all of its vertical neighbors.
                tempx = tranx;
                tempy = trany;
                while(tempy>0){
                    int u_node = (tempy-1)*x_board + tranx;
                    edgelist.push_back({i,u_node,1});
                    tempy--;
                }
                tempx = tranx;
                tempy = trany;
                while(tempy<y_board-1){
                    int  d_node = (tempy+1)*x_board + tranx;
                    edgelist.push_back({i,d_node,1});
                    tempy++;
                }
                tempx = tranx;
                tempy = trany;
            }
            if(shit == true){
                // Upper left. Based on up-left start.
                int uln;
                uln = (x_board) + 1;
                // Lower right;
                int lrn;
                lrn = nodes - x_board -2;
                edgelist.push_back({uln,lrn,1});
                edgelist.push_back({lrn,uln,1});
            }
            vector<vector<int>> adjmat = edge2matrix(&edgelist,nodes);
            int s_node = (ypos*x_board) + xpos;
            vector<vector<int>> djiked = djik(adjmat,s_node);
            //printst(djiked);
            for(int i=0; i<djiked.size();i++){
                //djik[i][0]
                int x = i%x_board;
                int y = i/x_board;
                moveboard[y][x] = djiked[i][0];
            }
        }else if(piece == "knight"){
            int xpos = x_piece;
            int ypos = mody;
            int nodes = (x_board*y_board);
            vector<vector<int>> edgelist;
            for(int i=0;i<nodes;i++){
                int tranx = i%x_board;
                int trany = i/x_board;

                // Uppermost LR.
                if((trany-2)>=0 && (tranx-1)>=0){
                    int nx = tranx-1;
                    int ny = trany-2;
                    int n = (ny*x_board) + nx;
                    edgelist.push_back({i,n,1});
                }
                if((trany-2)>=0 && (tranx+1)<x_board){
                    int nx = tranx+1;
                    int ny = trany-2;
                    int n = (ny*x_board) + nx;
                    edgelist.push_back({i,n,1});
                }
                // Uppermid LR
                if((trany-1)>=0 && (tranx-2)>=0){
                    int nx = tranx-2;
                    int ny = trany-1;
                    int n = (ny*x_board) + nx;
                    edgelist.push_back({i,n,1});
                }
                if((trany-1)>=0 && (tranx+2)<x_board){
                    int nx = tranx+2;
                    int ny = trany-1;
                    int n = (ny*x_board) + nx;
                    edgelist.push_back({i,n,1});
                }
                // Lowermid LR
                if((trany+1)<y_board && (tranx-2)>=0){
                    int nx = tranx-2;
                    int ny = trany+1;
                    int n = (ny*x_board) + nx;
                    edgelist.push_back({i,n,1});
                }
                if((trany+1)<y_board && (tranx+2)<x_board){
                    int nx = tranx+2;
                    int ny = trany+1;
                    int n = (ny*x_board) + nx;
                    edgelist.push_back({i,n,1});
                }
                // Lowermost LR
                if((trany+2)<y_board && (tranx-1)>=0){
                    int nx = tranx-1;
                    int ny = trany+2;
                    int n = (ny*x_board) + nx;
                    edgelist.push_back({i,n,1});
                }
                if((trany+2)<y_board && (tranx+1)<x_board){
                    int nx = tranx+1;
                    int ny = trany+2;
                    int n = (ny*x_board) + nx;
                    edgelist.push_back({i,n,1});
                }
            }
            if(shit == true){
                // Upper left. Based on up-left start.
                int uln;
                uln = (x_board) + 1;
                // Lower right;
                int lrn;
                lrn = nodes - x_board -2;
                edgelist.push_back({uln,lrn,1});
                edgelist.push_back({lrn,uln,1});
            }
            vector<vector<int>> adjmat = edge2matrix(&edgelist,nodes);
            int s_node = (ypos*x_board) + xpos;
            vector<vector<int>> djiked = djik(adjmat,s_node);
            //printst(djiked);
            for(int i=0; i<djiked.size();i++){
                //djik[i][0]
                int x = i%x_board;
                int y = i/x_board;
                moveboard[y][x] = djiked[i][0];
            }
        }
        
        
        
        
        
        
        
        
        
        
        /*for(int i=0; i<y_board;i++){
            for(int j=0;j<x_board;j++){
                cout << moveboard[i][j] << " |";
            }
            cout << endl;
        }*/

        for(int i=0;i<moveboard.size();i++){
            for(int j=0;j<x_board;j++){
                if(moveboard[(moveboard.size()-1)-i][j] == 999){
                    cout << -1 << endl;
                } else{
                    cout << moveboard[(moveboard.size()-1)-i][j] << endl;
                }
            }
        }
    }
