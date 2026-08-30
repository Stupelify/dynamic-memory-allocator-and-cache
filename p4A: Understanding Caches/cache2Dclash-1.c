// Harshit Goyal gg04
int arr[128][8];

int main(){
    for (int i=0; i<100; i++){
        for (int rows = 0; rows<128; rows = rows+64){
            for (int cols = 0; cols<8; cols++){
                arr[rows][cols] = i + rows + cols;
            }
        }
    }
    return 0;
}
