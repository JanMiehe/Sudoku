#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <cstdlib>
#include <algorithm>
#include <ctime>

using namespace std;
const int block = 1;
const int grid = block*block;

//-creat Sudoku-
vector<int> mix(int grid){
    vector<int> positions(grid);
    for (int i = 0; i < grid; i++) positions[i] = i+1;
    random_device rd;
    mt19937 g(rd());
    std::shuffle(positions.begin(), positions.end(), g);
    return positions;
}

    //for back traking
bool isSafe(int board[grid][grid],int row, int col, int num){
    for(int x = 0; x<grid;x++){
        if (board[row][x] == num || board[x][col]==num)
            return false;
        
    }
    int startRow = row - row%block;
    int startCol = col - col%block;

    for(int i=0;i<block; i++){
        for(int j=0;j<block; j++){
            if (board[i+startRow][j+startCol] == num )
                return false;
        }
    }
    return true; 
}
    //checks is generatet sudoko is correct
bool solveSudoku(int board[grid][grid]){
    for(int row=0;row<grid;row++){
        
        for(int col=0;col<grid;col++){
            if(board[row][col]==0){
                
                
                for(int num=1;num <=grid;num++){
                    if(isSafe(board,row,col,num)==true){
                        board[row][col] = num;
                        if(solveSudoku(board)==true){
                            return true;
                        }
                        board[row][col]=0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}
void generateBoard(int board[grid][grid]){
    srand(time(0));
    solveSudoku(board);
}
//removes random numbers
void removenum(int board[grid][grid],int boardX[grid][grid],int count){
    while(count >0){
        int cellID = rand()%((grid*grid));
        int i = cellID / grid;
        int j = cellID % grid;
        if (board[i][j] != 0){
            board[i][j]=0;
            boardX[i][j]=1;
            count--;
        }
    }
}
//ckecks players Sudoku
bool isValidSudoku(int board[grid][grid]){
    bool row[grid][grid+1]={false};
    bool col[grid][grid+1]={false};
    bool box[grid][grid+1]={false};

    for(int i =0;i<grid;i++){
        for(int j =0;j<grid;j++){
            int num=board[i][j];
            if (num<1||num>grid)return false;
            int boxIndex = (i/block) * block + j /block;
            if(row[i][num]||col[j][num]||box[boxIndex][num]){
                return false;
            }
            row[i][num]=col[j][num]=box[boxIndex][num]=true;
        }
    }
    return true;
}
//prints board
void printBoard(int board[grid][grid]){
    for(int i=0;i<grid;i++){
        cout<<endl;
        for(int j=0;j<grid;j++){
            if(board[i][j] ==0){
                cout<<". ";
            }
            else{
                cout<<board[i][j]<<" ";
            }
            
        }
    }
    cout<<endl;
}

void printRemovedBoard(int boardX[grid][grid]){
    for(int i=0;i<grid;i++){
        cout<<endl;
        for(int j=0;j<grid;j++){
            cout<<boardX[i][j]<<" ";
        }
    }
    cout<<endl;
}

int main(){
    int inputCol,inputRow,inputNum,emptycells;
    //emptycells=4;
    int cont =0;
    char debug;
    bool end=true,a=true; 
    
    int board[grid][grid] = {0};
    int boardX[grid][grid] = {0};

    vector<int> positions = mix(grid);
    for(int l=0;l<grid;l++){
        board[0][l]=positions[l];
    }
    cout<<"Start"<<endl;
    cout<<"Blank spaces: "<<endl;
    cin>>emptycells;
    generateBoard(board);
    removenum(board,boardX,emptycells);
    printBoard(board);
    cout<<endl;

    while(a){
        
        cout<<endl<<"Row, Col , Num: "<<endl;
        cin>>inputRow;
        cin>>inputCol;
        cin>>inputNum;
        
        //checks if tile was already taken
        
        if(boardX[inputRow-1][inputCol-1] != 1){
            cout<<"Error this Tile cant be changed"<<endl;
        }
        else if(boardX[inputRow-1][inputCol-1] == 1){
            board[inputRow-1][inputCol-1]=inputNum;
            printBoard(board);
        }
        cout<<"Finish?"<<endl;
        cin>>debug;
        if(debug=='y'){
            a=false;
        }
    }
    

    if(isValidSudoku(board)){
        cout<<endl<<" Its corect";
    }
    else{
        cout<<endl<<" Its not correct";
    }
    

}


