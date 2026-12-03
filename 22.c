#include<stdio.h>

char board[20][20];
int n;

int isSafe(int row, int col) {

    int i, j;

    // Check upper side
    for(i = 0; i < row; i++) {
        if(board[i][col] == 'Q')
            return 0;
    }

    // Check upper-left diagonal
    for(i = row, j = col; i >= 0 && j >= 0; i--, j--) {
        if(board[i][j] == 'Q')
            return 0;
    }

    // Check upper-right diagonal
    for(i = row, j = col; i >= 0 && j < n; i--, j++) {
        if(board[i][j] == 'Q')
            return 0;
    }

    return 1;
}


int solveNqueens(int row){

    if(row==n){
            return 1;
        }
    for(int col=0;col<n;col++){
        
        if(isSafe(row,col)){
            board[row][col]='Q';
            
            if(solveNqueens(row+1)){
                return 1;
            };
                
            
            board[row][col]='.';

        }

    }
    return 0;
}

int main(){
    printf("Enter N: ");
    scanf("%d", &n);

    if(n < 1 || n > 20) {
        printf("Invalid N");
        return 0;
    }

    // Initialize board
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            board[i][j] = '.';
        }
    }

    if(solveNqueens(0)){
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                printf("%c",board[i][j]);
            }
            printf("\n");
        }
    }else{
        printf("no solution exists");
    }



}
