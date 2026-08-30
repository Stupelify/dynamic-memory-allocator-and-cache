// Harshit Goyal gg04
int arr[3000][500];

int main(){
    for (int rows = 0; rows<3000; rows++){
        for (int cols = 0; cols<500; cols++){
            arr[rows][cols] = rows+cols;
        }
    }
    return 0;
}
