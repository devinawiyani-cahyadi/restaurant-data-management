#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct source{
    char restaurant[50];
    char city[50];
    int cost;
    char currency[50];
    int price;
    double rate;
    char ratingText[50];
    int votes;
};

//membaca data dari file
int readData(source customer[]){
    int size = 0; 
    FILE *fp = fopen("restaurant.csv", "r"); //membuka file CSV untuk dibaca

    if (fp == NULL){
        printf("Error opening file\n"); //jika file gagal dibuka
    } else {
        fscanf(fp, "%*[^\n]\n"); // untuk skip baris header pertama
        while (fscanf(fp, "%[^,],%[^,],%d,%[^,],%d,%lf,%[^,],%d\n",
                      customer[size].restaurant,
                      customer[size].city,
                      &customer[size].cost,
                      customer[size].currency,
                      &customer[size].price,
                      &customer[size].rate,
                      customer[size].ratingText,
                      &customer[size].votes) == 8){ //loop selama fscanf berhasil membaca 8 field (data lengkap)

 		    //hapus karakter newline/carriage return di tiap string
            customer[size].restaurant[strcspn(customer[size].restaurant, "\r\n")] = 0;
            customer[size].city[strcspn(customer[size].city, "\r\n")] = 0;
            customer[size].currency[strcspn(customer[size].currency, "\r\n")] = 0;
            customer[size].ratingText[strcspn(customer[size].ratingText, "\r\n")] = 0;

            size++; //increment jumlah data yang berhasil dibaca
        }
    }
    fclose(fp); //tutup file
    return size;  //kembalikan jumlah data yang dibaca
}

//1. DISPLAY
void printMenu1(source customer[], int size, int jumlahBaris){
	//cetak header pada tabel
    printf("%-26s %-17s %-15s %-19s %-12s %-9s %-14s %-7s\n",
           "Restaurant name", "City", "Cost for two", "Currency",
           "Price range", "Rating", "Rating text", "Votes");
           //%-26s dst: mengatur lebar kolom & rata kiri

    if (jumlahBaris <= size){
      //cetak sesuai jumlah baris diminta
        for (int i=0;i<jumlahBaris;i++){
            printf("%-26s %-17s %-15d %-19s %-12d %-9.1lf %-14s %-7d\n",
                   customer[i].restaurant,
                   customer[i].city,
                   customer[i].cost,
                   customer[i].currency,
                   customer[i].price,
                   customer[i].rate,
                   customer[i].ratingText,
                   customer[i].votes);
                   //%-26d dll: format kolom angka/string, rata kiri
        }
    } else {
       //cetak semua data jika jumlahBaris > size
        for (int i=0;i<size;i++){
            printf("%-26s %-17s %-15d %-19s %-12d %-9.1lf %-14s %-7d\n",
                   customer[i].restaurant,
                   customer[i].city,
                   customer[i].cost,
                   customer[i].currency,
                   customer[i].price,
                   customer[i].rate,
                   customer[i].ratingText,
                   customer[i].votes);
         		   //%-26d dll: format kolom angka/string, rata kiri
        }
    }
}

//2. SEARCH
void cariData(source customer[], int size, char column[], char target[]){
    int ketemu = 0;

    //kolom tipe char
	if (strcmp(column, "Restaurant name") == 0 ||   
	    strcmp(column, "City") == 0 ||
	    strcmp(column, "Currency") == 0 ||
	    strcmp(column, "Rating text") == 0) {

        for (int i=0;i<size;i++){
	        if ((strcmp(column, "Restaurant name") == 0 && strcmp(target, customer[i].restaurant) == 0) ||   
			    (strcmp(column, "City") == 0 && strcmp(target, customer[i].city) == 0) ||
			    (strcmp(column, "Currency") == 0 && strcmp(target, customer[i].currency) == 0) ||
			    (strcmp(column, "Rating text") == 0 && strcmp(target, customer[i].ratingText) == 0)) {
                if (ketemu == 0){
                	//cetak header tabel sekali saat data pertama ditemukan
                    printf("\n%-26s %-17s %-15s %-19s %-12s %-9s %-14s %-7s\n",
                           "Restaurant Name", "City", "Cost for two", "Currency",
                           "Price range", "Rating", "Rating text", "Votes");
                }
                ketemu = 1; //tandai data ditemukan
                //cetak data yang cocok dengan target
                printf("%-26s %-17s %-15d %-19s %-12d %-9.1lf %-14s %-7d\n",
                       customer[i].restaurant, customer[i].city, customer[i].cost,
                       customer[i].currency, customer[i].price, customer[i].rate,
                       customer[i].ratingText, customer[i].votes);
            }
        }
    }

    //kolom tipe int
	else if (strcmp(column, "Cost for two") == 0 ||
	         strcmp(column, "Price range") == 0 ||
	         strcmp(column, "Votes") == 0) {
	
	    int valid = 1;
	    for (int i = 0; target[i] != '\0'; i++){
	        char c = target[i];
	        if (!(c >= '0' && c <= '9')){   
	            valid = 0;
	            break;
	        }
	    }
	
	    if (valid){
	        int targetInt = atoi(target); //ubah target string ke integer
	        for (int i=0;i<size;i++){
	            if ((strcmp(column, "Cost for two") == 0 && customer[i].cost == targetInt) ||
	                (strcmp(column, "Price range") == 0 && customer[i].price == targetInt) ||
	                (strcmp(column, "Votes") == 0 && customer[i].votes == targetInt)) {
	                if (ketemu == 0){
	                	//cetak header tabel sekali saat data pertama ditemukan
	                    printf("\n%-26s %-17s %-15s %-19s %-12s %-9s %-14s %-7s\n",
	                           "Restaurant Name", "City", "Cost for two", "Currency",
	                           "Price range", "Rating", "Rating text", "Votes");
	                }
	                ketemu = 1; //tandai data ditemukan
	                //cetak data yang cocok dengan target
	                printf("%-26s %-17s %-15d %-19s %-12d %-9.1lf %-14s %-7d\n",
	                       customer[i].restaurant, customer[i].city, customer[i].cost,
	                       customer[i].currency, customer[i].price, customer[i].rate,
	                       customer[i].ratingText, customer[i].votes);
	            }
	        }
	    }
	}
	
	//kolom tipe float 
	else if (strcmp(column, "Rating") == 0){
	    int valid = 1;
	    for (int i=0;target[i]!='\0';i++){
	        char c = target[i];
	        if (!((c >= '0' && c <= '9') || c == '.' || c == '-')){
	            valid = 0; //tandai input tidak valid
	            break;
	        }
	    }
	    if (!valid){ //jika input tidak valid
	        printf("\nData not found!\n");
	        return; 
	    }
	
	    double targetFloat = atof(target); //ubah target string ke float
	    for (int i = 0; i < size; i++){
	        double selisih = customer[i].rate - targetFloat;
	        if (selisih < 0) selisih = -selisih; //hitung selisih absolut
	
	        if (selisih < 0.0001){ //dianggap sama kalau bedanya hampir nol
	            if (ketemu == 0){
	            	//cetak header tabel sekali saat data pertama ditemukan
	                printf("\n%-26s %-17s %-15s %-19s %-12s %-9s %-14s %-7s\n",
	                       "Restaurant Name", "City", "Cost for two", "Currency",
	                       "Price range", "Rating", "Rating text", "Votes");
	            }
	            ketemu = 1; //tandai data ditemukan
	            //cetak data yang cocok dengan target
	            printf("%-26s %-17s %-15d %-19s %-12d %-9.1lf %-14s %-7d\n",
	                   customer[i].restaurant, customer[i].city, customer[i].cost,
	                   customer[i].currency, customer[i].price, customer[i].rate,
	                   customer[i].ratingText, customer[i].votes);
	        }
	    }
	}

    if (!ketemu){
        printf("\nData not found!\n"); //tampilkan jika data tidak ditemukan
    }
}

//3. SORT
void sortData(source customer[], int size, char column[], const char* order){
    for (int i=1;i<size;i++){
        for (int j=size-1;j>=i;j--){
            int swap = 0; //penanda apakah perlu tukar data
			
			//cek kolom Restaurant name
            if (strcmp(column, "Restaurant name") == 0){
                if (strcmp(order, "asc") == 0){
                    if (strcmp(customer[j].restaurant, customer[j - 1].restaurant) < 0) swap = 1;
                } else{
                    if (strcmp(customer[j].restaurant, customer[j - 1].restaurant) > 0) swap = 1;
                }
            }
            
            //cek kolom City
            else if (strcmp(column, "City") == 0){
                if (strcmp(order, "asc") == 0){
                    if (strcmp(customer[j].city, customer[j - 1].city) < 0) swap = 1;
                } else{
                    if (strcmp(customer[j].city, customer[j - 1].city) > 0) swap = 1;
                }
            }
            
            //cek kolom Cost for two
            else if (strcmp(column, "Cost for two") == 0){
                if (strcmp(order, "asc") == 0){
                    if (customer[j].cost < customer[j - 1].cost) swap = 1;
                } else{
                    if (customer[j].cost > customer[j - 1].cost) swap = 1;
                }
            }
            
            //cek kolom Currency
            else if (strcmp(column, "Currency") == 0){
                if (strcmp(order, "asc") == 0){
                    if (strcmp(customer[j].currency, customer[j - 1].currency) < 0) swap = 1;
                } else{
                    if (strcmp(customer[j].currency, customer[j - 1].currency) > 0) swap = 1;
                }
            }
            
            //cek kolom Price range
            else if (strcmp(column, "Price range") == 0){
                if (strcmp(order, "asc") == 0){
                    if (customer[j].price < customer[j - 1].price) swap = 1;
                } else {
                    if (customer[j].price > customer[j - 1].price) swap = 1;
                }
            }
            
            //cek kolom Rating
            else if (strcmp(column, "Rating") == 0){
                if (strcmp(order, "asc") == 0){
                    if (customer[j].rate < customer[j - 1].rate) swap = 1;
                } else{
                    if (customer[j].rate > customer[j - 1].rate) swap = 1;
                }
            }
            
            //cek kolom Rating text
            else if (strcmp(column, "Rating text") == 0){
                if (strcmp(order, "asc") == 0){
                    if (strcmp(customer[j].ratingText, customer[j - 1].ratingText) < 0) swap = 1;
                } else{
                    if (strcmp(customer[j].ratingText, customer[j - 1].ratingText) > 0) swap = 1;
                }
            }
           
           	//cek kolom Votes
            else if (strcmp(column, "Votes") == 0){
                if (strcmp(order, "asc") == 0){
                    if (customer[j].votes < customer[j - 1].votes) swap = 1;
                } else{
                    if (customer[j].votes > customer[j - 1].votes) swap = 1;
                }
            }

            if (swap){ 
                struct source temp = customer[j];
                customer[j] = customer[j - 1];
                customer[j - 1] = temp; //tukar data
            }
        }
    }
}

//4. EXPORT
void exportData(source customer[], int size, char fileName[]){
    FILE *fp = fopen(fileName, "w");
    if (fp == NULL){ //validasi apakah file bisa dibuka
        printf("Error opening file\n"); //gagal buka file
    }else{ 
    	//cetak header CSV
		fprintf(fp,
        "Restaurant Name,"
        "City,"
        "Cost for two,"
        "Currency,"
        "Price range,"
        "Rating,"
        "Rating text,"
        "Votes\n");
            
    for (int i=0;i<size;i++){
    	//tulis data customer ke file
        fprintf(fp, "%s," "%s," "%d," "%s," "%d," "%lf," "%s," "%d\n",
                customer[i].restaurant,
                customer[i].city,
                customer[i].cost,
                customer[i].currency,
                customer[i].price,
                customer[i].rate,
                customer[i].ratingText,
                customer[i].votes);
    	}
	}

    fclose(fp); //tutup file
}

int main(){
    source customer[8000]; //deklarasi array struct untuk menampung data
    int size = readData(customer); //baca data dari file, lalu simpan ke struct
    int pilihan; //variabel untuk memilih menu

    do{
    	//cetak menu utama
 		printf("What do you want to do?\n");
		printf("1. Display data\n");
		printf("2. Search Data\n");
		printf("3. Sort Data\n");
		printf("4. Export Data\n");
		printf("5. Exit\n");
		
        printf("Your choice: ");
        scanf("%d", &pilihan); //input pilihan
        getchar();

        //MENU 1
	if (pilihan == 1){
	    int jumlahBaris;
	    printf("Number of rows: ");
	
	    // cek apakah input berhasil dibaca sebagai integer
	    if (scanf("%d", &jumlahBaris) != 1){ //jika input bukan angka, scanf gagal(return !=1) 
	        printf("\nInvalid number of row!\n"); 
	        while (getchar() != '\n'); //bersihkan buffer
	    } else {
	        printf("\n");
	        getchar();
	
	        if (jumlahBaris <= 0){ //validasi, angka harus positif
	            printf("Invalid! Please input positive number\n"); 
	        } else { //jika input valid, panggil function
	            printMenu1(customer, size, jumlahBaris);
	        }
	    }
	}
        
        //MENU 2
	else if (pilihan == 2){
	    char column[60];
	    char target[60];
	
	    printf("Choose column: ");
	    scanf("%[^\n]", column);
	    getchar();
	
		//validasi nama kolom
	    if (strcmp(column, "Restaurant name") != 0 &&
	        strcmp(column, "City") != 0 &&
	        strcmp(column, "Cost for two") != 0 &&
	        strcmp(column, "Currency") != 0 &&
	        strcmp(column, "Price range") != 0 &&
	        strcmp(column, "Rating") != 0 &&
	        strcmp(column, "Rating text") != 0 &&
	        strcmp(column, "Votes") != 0) {
	    
	        printf("\nInvalid column name!\n"); //jika kolom tidak valid
	    } else {
	        printf("What data do you want to find? ");
	        scanf("%[^\n]", target);
	        getchar();
	
	        cariData(customer, size, column, target); //memanggil fucntion
	    }
	}

	//MENU 3
	else if (pilihan == 3){
	    printf("Choose column: ");
	    char column[60];
	    scanf("%[^\n]", column); 
		getchar();
	
	    int invalid = 1; //penanda apakah kolom valid
	    //validasi nama kolom
	    if (strcmp(column, "Restaurant name") != 0 &&
	        strcmp(column, "City") != 0 &&
	        strcmp(column, "Cost for two") != 0 &&
	        strcmp(column, "Currency") != 0 &&
	        strcmp(column, "Price range") != 0 &&
	        strcmp(column, "Rating") != 0 &&
	        strcmp(column, "Rating text") != 0 &&
	        strcmp(column, "Votes") != 0) {
	        printf("\nInvalid column name!\n"); //jika kolom tidak valid
	    } else{
	        invalid = 0; //kolom valid
	    }
	
	    if (!invalid){
	        printf("Sort ascending (asc) or descending (desc)? ");
	        char option[10];
	        scanf("%s", option); getchar();
	
	        if (_stricmp(option, "asc") == 0) {
	            sortData(customer, size, column, "asc"); //mengurutkan dari kecil ke besar
	        }
	        else if (_stricmp(option, "desc") == 0) {
	            sortData(customer, size, column, "desc"); //mengurutkan dari besar ke kecil
	        }
	        else{
	            printf("\nERROR! Please input asc or desc\n"); //input salah
	            printf("\nENTER TO CONTINUE\n");
	            getchar();
	            system("cls"); //membersihkan tampilan agar tidak menumpuk
	            continue;
	        }
	
	        int displayLimit; //batas tampilan data
	        if (size < 10){
	            displayLimit = size;
	        } else {
	            displayLimit = 10;
	        }
			//cetak tabel header
	        printf("\n%-25s %-18s %-15s %-20s %-12s %-9s %-13s %-7s\n",
	               "Restaurant Name", "City", "Cost for two", "Currency",
	               "Price range", "Rating", "Rating text", "Votes");
	        //tampilkan data sesuai batas
		    for (int i = 0; i < displayLimit; i++) {
	            printf("%-25s %-18s %-15d %-20s %-12d %-9.1lf %-13s %-7d\n",
	                   customer[i].restaurant, customer[i].city, customer[i].cost,
	                   customer[i].currency, customer[i].price, customer[i].rate,
	                   customer[i].ratingText, customer[i].votes);
	        }
	    }
	}

	//MENU 4
	else if (pilihan == 4){
	    printf("File name: ");
	    char fileName[120];
	    scanf("%[^\n]", fileName); 
		getchar();
	
		//validasi apakah input nama file sudah ada ".csv" atau tidak, jika belum ada, ditambahkan
	    if (strstr(fileName, ".csv") == NULL){
	        strcat(fileName, ".csv"); //menambahkan ".csv" pada nama file
	    }
	    
	    exportData(customer, size, fileName); //memanggil function
	    printf("Data successfully written to file %s!\n", fileName); //konfirmasi sukses
	}
	
	else if (pilihan == 5){
		break; //memberhentikan loop dan keluar
	}
        printf("\nENTER TO CONTINUE\n"); //jeda sebelum lanjut
        getchar();
        system("cls"); //membersihkan tampilan agar tidak menumpuk 

    } while (pilihan != 5); //saat inputnya 5, program akan berhenti 

    return 0;
}
