
//=====================NOTE PENTING====================
//login untuk pelangan harus registrasi terlebih dahulu
//sedankan untuk admin langsung login menggunakan 
//identity  : adminid
//pasword   : adminpw

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct aRegister{
    char iden[40];
    char pwor[40];
    int save;
}data3;

struct aBarang{
    char nama[40];
    char type[40];
    int harga;      
}data;

struct aKeranjang{
    char knama[40];
    char ktype[40];
    int kharga;
}dx;

struct aRiwayat{
    char org[40];
    char alamat[40];
    int totalHarga;
}data1;

void menambahObat();
// void daftarObatNonAskending();
void daftarObat();
void hapusObat();
void riwayatTransaksi();

void topup(int *a);
void tampilTipe();
void serchObat();
void pesanObat();

void kurangiKeranjang();
void openkeranjang(int *ptr);
void kosongkanKeranjang();

void ambilDataSaldo(int *ptr, char *strId, char *strPw);
void simpanDataSaldo(int *ptr, char *strId, char *strPw);

int main(){
    system("cls");
    int bkk=1;
    
    char idadmin[40];
    char pwadmin[40];

    char idpel[40];
    char pwpel[40];

    int user;
    int counter=3;
    int operasi=0;

    do{
        printf("login sebagai?\n");
        printf("1) admin\n");
        printf("2) pelanggan\n");
        printf("masukan iput: ");
        scanf("%d",&user); getchar();
    }while((user!=1)&&(user!=2));


    if      (user==1){
        do{
            printf("masukan id: "); gets(idadmin);
            printf("masukan pw: "); gets(pwadmin);

            if((strcmp(idadmin,"adminid")==0)&&(strcmp(pwadmin,"adminpw")==0)){
                printf("\nberhasil login\n");
                operasi=1;
                
            }else{
                printf("\ngagal login, sisa percobaan : %d\n",counter-1);
                counter--;
            }
        }while( (operasi!=1) && (counter>0) );

    }else if(user==2){
        int userOpsi;
        do{
            do{
                printf("1) register\n");
                printf("2) login\n");
                printf("pilih menu: ");
                scanf("%d",&userOpsi); getchar();
            }while((userOpsi!=1)&&(userOpsi!=2));


            if      (userOpsi==1){
                FILE *ac1;
                ac1=fopen("aRegister.txt","ab");
                printf("lengkapi pendaftaan anda\n");
                printf("masukan id: ");
                gets(data3.iden);
                printf("masukan pw: ");
                gets(data3.pwor);
                data3.save=0;
                
                fwrite(&data3,sizeof(data3),1,ac1);
                fclose(ac1);

                printf("\nBerhasil daftar akun pelanggan\n\n");
                
            }else if(userOpsi==2){
                do{ 
                    printf("masukan id: "); gets(idpel);
                    printf("masukan pw: "); gets(pwpel);

                    FILE *ac2;
                    ac2=fopen("aRegister.txt","r");

                    while(fread(&data3,sizeof(data3),1,ac2)==1){
                        if((strcmp(idpel,data3.iden)==0)&&(strcmp(pwpel,data3.pwor)==0)){
                            printf("\nberhasil login\n");
                            operasi=2;
                            break;
                        }
                    }   
                    fclose(ac2);
                    if( (operasi!=2) && (counter>0) ){
                        printf("gagal login, sisa percobaan : %d\n",counter-1);
                        counter--;
                        
                    }
                }while( (operasi!=2) && (counter>0) );
            }

        }while(userOpsi==1);
    }

    if( (operasi!=2) && (operasi!=1) && (counter<1) )
    {
        int back=0;
        do{

            printf("percobaan habis apakah ingin kembali mencoba login?\n");
            printf("1) untuk ke menu login\n");
            printf("2) untuk keluar program\n");
            printf("masukan input: ");
            scanf("%d",&back);

        }while( (back!=1) && (back!=2) );

        if(back==1)
        {
            main();
            return 0;
        }
    }

    if(operasi==1){
        printf("\n=========ADMIN=========\n");
    int opsi;
    int ulang;
    do{
        printf("\n1) menambah obat\n");
        printf("2) lihat daftar obat\n");
        printf("3) hapus daftar obat\n");
        printf("4) riwayat transaksi\n");
        printf("5) keluar\n");
        printf("masukan input: ");

        scanf("%d",&opsi); getchar();
            system("cls");


        if      (opsi==1){
            menambahObat();

            ulang=1;
        }else if(opsi==2){
            // daftarObatNonAskending();  fungsi ini menampilkan tapi gak askending
            daftarObat();
            ulang=1;
        }else if(opsi==3){
            daftarObat();
            hapusObat();

            ulang=1;
        }else if(opsi==4){
        
            riwayatTransaksi();
            ulang=1;
        }else if(opsi==5){
        

            ulang=0;
            bkk=0;
        }else{
            printf("masukan input sesuai nomor di daftar!\n");

            ulang=1;
        }
    }while(ulang==1);
    


    }else if(operasi==2){
        int saldo=0;
        int pilih;
        int loop=1;
        ambilDataSaldo(&saldo,idpel,pwpel);     

        printf("\n=============USER===========\n");

        do{

            printf("\nselamat datang di D'Pharmacy\n");
            printf("saldo anda Rp.%d\n",saldo);
            printf("1) Top up\n");
            printf("2) Lihat daftar obat\n");
            printf("3) Tampilkan tipe obat tertentu\n");
            printf("4) Cari obat\n");
            printf("5) Pesan obat\n");
            printf("6) Hapus pesanan dikeranjang\n");
            printf("7) Lihat keranjang dan check out\n");
            printf("8) Keluar\n");
            printf("masukan input: ");
            scanf("%d",&pilih); getchar();
                system("cls");

            if      (pilih==1){
                topup(&saldo);
                loop=1;
            }else if(pilih==2){
                daftarObat();
                loop=1;
            }else if(pilih==3){
                tampilTipe();

                loop=1;
            }else if(pilih==4){
                serchObat();
                loop=1;
            }else if(pilih==5){
                daftarObat();
                pesanObat();
            loop=1;
            }else if(pilih==6){
                kurangiKeranjang();
                loop=1;
            }else if(pilih==7){
                openkeranjang(&saldo);
                loop=1;
            }else if(pilih==8){
                kosongkanKeranjang();
                simpanDataSaldo(&saldo,idpel,pwpel);
                loop=0;
                bkk=loop;
            }else{

                loop=1;
            }
        }while(loop==1);

    }


    if( bkk==0 )
    {
        int back;

        do{
            printf("\nTelah keluar dari MENU DASHBOARD\n");
            printf("1) kemali login\n");
            printf("2) keluar program\n");
            printf("input: ");
            scanf("%d",&back);
        }while( (back!=1) && (back!=2) );

        if( (back==1) )
        {
            main();
            return 0;
        }
    }

    return 0;
}

void menambahObat(){
    FILE *acuan;
    acuan= fopen("aBarang.txt","ab");
    int n; printf("masukan berapa jenis obat yang ingin di input: "); scanf("%d",&n); getchar();
    int z;
    for(z=0;z<n;z++){
        printf("obat ke-%d\n",z+1);
        printf("nama obat\t: "); gets(data.nama);
        printf("type obat\t: "); gets(data.type);
        printf("harga obat\t: Rp.");scanf("%d",&data.harga); getchar();
        fwrite(&data,sizeof(data),1,acuan);
    }

    fclose(acuan);
}

// void daftarObatNonAskending(){
//  FILE *acuan;
//  acuan= fopen("aBarang.txt","r");

//  int n=0;
//  while(fread(&data,sizeof(data),1,acuan)==1){
//      printf("obat ke-%d\n",n+1);
//      printf("nama obat\t: %s\n",data.nama);
//      printf("type obat\t: %s\n",data.type);
//      printf("harga obat\t: %d\n",data.harga); 
//      n++;
//  }

//  fclose(acuan);
    
// }    

void daftarObat(){
    FILE *salin;
    salin=fopen("aBarang.txt","rb");

    int nsalin=0;
    while(fread(&data,sizeof(data),1,salin)==1){
        nsalin++;
    }
    rewind(salin);

    char  obat[nsalin][40];
    char jtype[nsalin][40];
    int hargaObat[nsalin];

    nsalin=0;
    while(fread(&data,sizeof(data),1,salin)==1){
        
        strcpy(obat [nsalin],data.nama);
        
        strcpy(jtype[nsalin],data.type);
        hargaObat[nsalin]=data.harga;

        nsalin++;
    }

    fclose(salin);

    char temp[100];
    int tempHarga;

    for(int z=0;z<(nsalin-1);z++){
        int x_min=z;
        for(int x=z+1;x<nsalin;x++){
            if(strcmp(obat[x],obat[x_min])<0){
                x_min=x;
            }
        }
        if(x_min!=z){
            strcpy(temp,obat[z]);
            strcpy(obat[z],obat[x_min]);
            strcpy(obat[x_min],temp);

            strcpy(temp,jtype[z]);
            strcpy(jtype[z],jtype[x_min]);
            strcpy(jtype[x_min],temp);

            tempHarga=hargaObat[z];
            hargaObat[z]=hargaObat[x_min];
            hargaObat[x_min]=tempHarga;
        }
    }

    for(int z=0;z<nsalin;z++){              // sudah salin array dan di urutkan
        printf("daftar ke-%d\n",z+1);
        printf("nama obat\t: %s\n",obat[z]);
        printf("tipe obat\t: %s\n",jtype[z]);
        printf("harga obat\t: Rp.%d\n",hargaObat[z]);
    }
}

void hapusObat(){
    FILE *acuan;
    acuan= fopen("aBarang.txt","rb");

    FILE *acuan2;
    acuan2= fopen("aBarang2.txt","wb");

    char hps[40];
    char hpst[40];
    printf("\nNAMA OBAT yang ingin dihapus: "); gets(hps);
    printf("TYPE OBAT yang ingin dihapus: "); gets(hpst);

    while(fread(&data,sizeof(data),1,acuan)==1){
        if( ! ((strcmp(data.nama,hps)==0)  &&  (strcmp(data.type,hpst)==0))  ){
            fwrite(&data,sizeof(data),1,acuan2);
        }


        if((strcmp(data.nama,hps)==0)&&(strcmp(data.type,hpst)==0)){
            printf("\nobat %s bertipe %s seharga Rp.%d telah dihapus\n",data.nama,data.type,data.harga);
        }
    }


    fclose(acuan); fclose(acuan2);

    remove("aBarang.txt");
    rename("aBarang2.txt","aBarang.txt");

}

void riwayatTransaksi(){
    FILE *acuan;
    acuan= fopen("aRiwayat.txt","rb");

    printf("\n========RIWAYAT TRANSAKSI========:\n");
    int n=0;
    while(fread(&data1,sizeof(data1),1,acuan)==1){
        printf("pembelian ke-%d\n",n+1); 
        printf("nama\t\t: %s\n",data1.org);
        printf("alamat\t\t: %s\n",data1.alamat);
        printf("total nominal\t: Rp.%d\n",data1.totalHarga);
        n++;
    }
    fclose(acuan);
}

void topup(int *a){
    int wadah;
    printf("masukan nominal dalam satuan rupiah\n");
    printf("masukan input : Rp."); scanf("%d",&wadah); getchar();
    *a=*a+wadah;
}

void tampilTipe(){
    printf("cari tipe yang ingin dilist: ");
    char caritipe[40]; gets(caritipe);

    FILE *salin;
    salin=fopen("aBarang.txt","rb");

    int nsalin=0;
    while(fread(&data,sizeof(data),1,salin)==1){
        nsalin++;
    }
    rewind(salin);

    char  obat[nsalin][40]; 
    char jtype[nsalin][40];
    int hargaObat[nsalin];

    nsalin=0;
    while(fread(&data,sizeof(data),1,salin)==1){
        
        strcpy(obat [nsalin],data.nama);
        
        strcpy(jtype[nsalin],data.type);
        hargaObat[nsalin]=data.harga;

        nsalin++;
    }
    fclose(salin);

    char temp[100];
    int tempHarga;

    for(int z=0;z<(nsalin-1);z++){ 
        int x_min=z;
        for(int x=z+1;x<nsalin;x++){
            if(strcmp(obat[x],obat[x_min])<0){
                x_min=x;
            }
        }
        if(x_min!=z){
            strcpy(temp,obat[z]);
            strcpy(obat[z],obat[x_min]);
            strcpy(obat[x_min],temp);

            strcpy(temp,jtype[z]);
            strcpy(jtype[z],jtype[x_min]);
            strcpy(jtype[x_min],temp);

            tempHarga=hargaObat[z];
            hargaObat[z]=hargaObat[x_min];
            hargaObat[x_min]=tempHarga;
        }
    }

    for(int z=0;z<nsalin;z++){              // sudah salin array dan di urutkan


        if(strcmp(caritipe,jtype[z])==0){
        printf("daftar ke-%d\n",z+1);
        printf("nama obat\t: %s\n",obat[z]);
        printf("tipe obat\t: %s\n",jtype[z]);
        printf("harga obat\t: Rp.%d\n",hargaObat[z]);
        }
    }
    
}

void serchObat(){
    printf("masukan nama obat yang ingin dicari: ");
    char cariobat[40]; gets(cariobat);
    FILE *acuan;
    acuan=fopen("aBarang.txt","rb");

    while(fread(&data,sizeof(data),1,acuan)==1){
        if(strcmp(cariobat,data.nama)==0){
            printf("obat\t\t: %s\n",data.nama);
            printf("tipe\t\t: %s\n",data.type);
            printf("harga\t\t: %d\n",data.harga);
        }
    }
    fclose(acuan);
}

void pesanObat(){

    printf("masukan nama obat dan tipe obat\n");
    printf("masukan nama obat: ");
    char namaObat[40]; gets(namaObat);
    printf("masukan tipe obat: ");
    char tipeObat[40]; gets(tipeObat);

    FILE *acuan;
    acuan=fopen("aBarang.txt","rb");

    FILE *acuan2;
    acuan2=fopen("aKeranjang.txt","ab");

    while(fread(&data,sizeof(data),1,acuan)==1){
        if((strcmp(namaObat,data.nama)==0)&&(strcmp(tipeObat,data.type)==0)){
            strcpy(dx.knama,data.nama);
            strcpy(dx.ktype,data.type);
            dx.kharga=data.harga;
            fwrite(&dx,sizeof(dx),1,acuan2);
        printf("\n%s yang bertipe %s seharga %d telah ditambah dikeranjang\n",dx.knama,dx.ktype,dx.kharga);

        }
    }

    fclose(acuan);
    fclose(acuan2);
}

void kurangiKeranjang(){
    FILE *acuan;
    acuan=fopen("aKeranjang.txt","rb");
    int urutanPesan=1;
    
    printf("===========KERANJANG ANDA============\n");

    while(fread(&dx,sizeof(dx),1,acuan)==1){
        printf("barang yang dipesan ke-%d\n",urutanPesan);
        printf("obat : %s\n",dx.knama);
        printf("tipe : %s\n",dx.ktype);
        printf("harga: Rp.%d\n",dx.kharga);
        urutanPesan++;
    }
    fclose(acuan);
    
    char hps[40]; char hps1[40];    
    printf("\nmasukan nama obat dengan type yang ingin dihapus\n");
    printf("nama obat: ");
    gets(hps);
    printf("type obat: ");
    gets(hps1);

    FILE *acuan1;
    acuan1=fopen("aKeranjang.txt","rb");

    FILE *acuan2;
    acuan2=fopen("aKeranjang2.txt","wb");

    while(fread(&dx,sizeof(dx),1,acuan1)==1){
        if( !( (strcmp(dx.knama,hps)==0) && (strcmp(dx.ktype,hps1)==0) ) ){
            fwrite(&dx,sizeof(dx),1,acuan2);
        }

        if( (strcmp(dx.knama,hps)==0) && (strcmp(dx.ktype,hps1)==0) ){
            printf("\nobat %s bertipe %s seharga Rp.%d telah dihapus\n",dx.knama,dx.ktype,dx.kharga);
        }

    }
    fclose(acuan1);
    fclose(acuan2);

    remove("aKeranjang.txt");
    rename("aKeranjang2.txt","aKeranjang.txt");

}


void openkeranjang(int *ptr){
    FILE *acuan;
    acuan=fopen("aKeranjang.txt","rb");
    int urutanPesan=1;
    int hargaFinal=0;
    int opsi;
    printf("===========KERANJANG ANDA============\n");

    while(fread(&dx,sizeof(dx),1,acuan)==1){

        printf("barang yang dipesan ke-%d\n",urutanPesan);

        printf("obat : %s\n",dx.knama);
        printf("tipe :%s\n",dx.ktype);
        printf("harga:%d\n",dx.kharga);
        hargaFinal=hargaFinal+dx.kharga;
        urutanPesan++;
    }
    fclose(acuan);
    printf("total pembayaran: Rp.%d\n",hargaFinal);

    if((*ptr>hargaFinal)&&hargaFinal!=0){
        printf("saldo anda cukup untuk melakukan check out\n");
        printf("ingin check out?\n");
        printf("1) ya\n");
        printf("2) tidak\n");
        printf("masukan input: ");
        scanf("%d",&opsi); getchar();

    }else{
        if(hargaFinal==0){
            printf("anda tidak memesan apapun\n");
        }else{
            printf("saldo anda kurang belum bisa check out\n");
            printf("lakukan topup terlebih dahulu\n");
        }
    }

    if(opsi==1){
        *ptr=*ptr-hargaFinal;

        char nm[40]; char am[40];
        printf("mohon mengisi nama dan alamat sebagai pendataan record \n");
        printf("pembelian.(record pembelian bisa dilihat di fitur admin)\n");
        printf("tulis nama anda: ");
        gets(nm); 
        printf("tulis alamat   : ");
        gets(am);

        FILE *acuan2;
        acuan2=fopen("aRiwayat.txt","ab");

        strcpy(data1.org,nm);
        strcpy(data1.alamat,am);
        data1.totalHarga=hargaFinal;
        fwrite(&data1,sizeof(data1),1,acuan2);
        fclose(acuan2);

        kosongkanKeranjang();

        printf("check out berhasil\n");
    }
}

void kosongkanKeranjang(){
        remove("aKeranjang.txt");           //hapus semua data tapi nanti lu bikin ulang
        FILE *acuan;
        acuan=fopen("aKeranjang.txt","wb");  //bikin ulang
        fclose(acuan);
}

void ambilDataSaldo(int *ptr, char *strId, char *strPw){ //2
    FILE *acuan=fopen("aRegister.txt","rb");

    while(fread(&data3,sizeof(data3),1,acuan)==1){
        if( (strcmp(data3.iden,strId)==0) && (strcmp(data3.pwor,strPw)==0) )
        {
            *ptr=data3.save;
        }
    }
    fclose(acuan);
}

void simpanDataSaldo(int *ptr, char *strId, char *strPw){ //funtion yg ini anomali 

    FILE *acuan1=fopen("aRegister.txt","rb");
    FILE *acuan2=fopen("aRegister2.txt","ab");

    while(fread(&data3,sizeof(data3),1,acuan1)==1){
        if( !( (strcmp(data3.iden,strId)==0) && (strcmp(data3.pwor,strPw)==0)  ) ){
            fwrite(&data3,sizeof(data3),1,acuan2);
        }
    }

    fclose(acuan1); fclose(acuan2);

    remove("aRegister.txt");
    rename("aRegister2.txt","aRegister.txt");
                                               
    FILE *acuan3=fopen("aRegister.txt","ab");
    strcpy(data3.iden,strId);
    strcpy(data3.pwor,strPw);
    data3.save=*ptr;
    fwrite(&data3,sizeof(data3),1,acuan3);

    fclose(acuan3);
}

