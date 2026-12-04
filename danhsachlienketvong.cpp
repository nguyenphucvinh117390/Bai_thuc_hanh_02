#include<stdio.h>
#include<stdlib.h>
typedef struct{
    char hoten[30];
    int masv;
    float d1,d2,d3; 
}Data;
typedef struct tagNode{
    Data infor;
    struct tagNode *link; 
}Node;
typedef struct{
    Node *pHead;
    Node *pTail;
    int spt; 
}LList;
void initList(LList *L){
    L ->pHead = NULL;
    L ->pTail = NULL;
    L ->spt = 0; 
} 
int emptyList(LList L){
    return (L.spt == 0); 
} 
void insert_Head(LList *L, Data x){
    Node *pp;
    pp = (Node*)malloc(sizeof(Node));
    pp -> infor = x;
    if(pp == NULL) return;
    //pp -> link = NULL;
    if(emptyList(*L)){
        L -> pHead = pp;
        L -> pTail = pp; 
        pp -> link = pp; 
    }else{
        pp -> link = L->pHead;
        L -> pHead = pp;
		L -> pTail -> link = L->pHead; 
    } 
    L -> spt++; 
} 
void insert_Tail(LList *L, Data x){
    Node *pp;
    pp = (Node*)malloc(sizeof(Node));
    if(pp == NULL)return; 
    pp -> infor = x;
    //pp -> link = NULL;
    if(emptyList(*L)){
        L->pHead = pp;
        L->pTail = pp;
        pp->link = pp;
    }else{
        pp->link = L->pHead;
        L->pTail->link = pp;
        L->pTail = pp; 
    }
    L -> spt++; 
} 
void insert_After(LList *L, Node *q,Data x){
    Node *pp;
    if(NULL == q) return;
    else{
        pp = (Node*)malloc(sizeof(Node));
        if(pp==NULL) return;
        pp -> infor = x;
        pp -> link = q -> link;
        q->link = pp;
        if(q == L->pTail) {
        	L->pTail = pp;
		}
		L -> pTail -> link = L->pHead;
        L -> spt++; 
    } 
} 
void del_Head(LList *L){
    Node *pp;
    if(emptyList(*L)) return;
    pp = L->pHead;
    if(L->pHead == L->pTail){
    	L->pHead = NULL;
    	L->pTail = NULL;
	}else{
		L->pHead = pp->link;
		L->pTail->link = L->pHead;
	}
	free(pp);
	L->spt--;
} 
void del_After(LList *L, Node *q){
    Node *pp;
    if(q == NULL || emptyList(*L)) return;
    pp = q->link;
    if(pp == q){
        L->pHead = NULL;
        L->pTail = NULL;
    }else{
        q->link = pp->link;
        if(pp == L->pHead){
            L->pHead = pp->link;
        }
        if(pp == L->pTail){
            L->pTail = q;
        }
        L->pTail->link = L->pHead;
    }
    free(pp);
    L->spt--;
}
void del_K(LList *L,int id){
	if(emptyList(*L)) return;
    Node *pp = L->pHead;
    Node *q = L->pTail;
    do{
    	if(pp->infor.masv == id){
    		if(pp == L->pHead){
    			del_Head(L);
			}else{
				del_After(L,q);
			}
			return;
		}
		q = pp;
		pp = pp -> link;
	}while(pp!=L->pHead);
}
void tach(LList L, LList *L1, LList *L2){
    initList(L1);
    initList(L2);
    if(emptyList(L)) return;
    Node *pp = L.pHead;
    do{
        float dtb = (pp->infor.d1 + pp->infor.d2 + pp->infor.d3) / 3;
        if(dtb < 4){
            insert_Tail(L1, pp->infor);
        }else{
            insert_Tail(L2, pp->infor);
        }

        pp = pp->link;
    }while(pp != L.pHead);
}
void ghep(LList L1, LList L2, LList *L){
    initList(L);
    Node *p1 = L1.pHead;
    Node *p2 = L2.pHead;
    
    int i = 0,j=0;

    while(i < L1.spt && j < L2.spt){
        insert_Tail(L, p1->infor);
        insert_Tail(L, p2->infor);

        p1 = p1->link;
        p2 = p2->link;
        
        i++;
        j++;
    }

    while(i < L1.spt){
        insert_Tail(L, p1->infor);
        p1 = p1->link;
        i++;
    }

    while(j < L2.spt){
        insert_Tail(L, p2->infor);
        p2 = p2->link;
        j++;
    }
}
void nhap(Data *x){
    printf("Nhap ma sv: ");
    scanf("%d", &(x ->masv));
    if(x -> masv > 0){
        printf("Nhap ten sv: "); 
        scanf("%s", (x -> hoten));
        printf("Nhap diem 1: "); 
        scanf("%f", &(x -> d1));
        printf("Nhap diem 2: "); 
        scanf("%f", &(x -> d2));
        printf("Nhap diem 3: "); 
        scanf("%f", &(x -> d3));
    } 
}
void in(Data x){
    printf("Ten: %s, Ma: %d, diem 1: %.2f, diem 2: %.2f, diem 3: %.2f\n", x.hoten, x.masv, x.d1, x.d2, x.d3);
} 
void processList(LList L){
	if(emptyList(L)) return;
    Node *pp = L.pHead;
    do{
    	in(pp->infor);
        pp = pp->link; 
	}while(pp != L.pHead);
} 
void duyetds(LList L){
    if(emptyList(L)) return;
    Node *p = L.pHead;
    do{
    	printf("%d - %s\n", p->infor.masv, p->infor.hoten);
    	p = p->link;
	}while(p!=L.pHead);
}
int main(){
    LList L,L1,L2;
    int kt = 0;
    Data x;
    initList(&L);
    initList(&L1);
    initList(&L2);
    do{
        printf("\n Chuong trinh lam viec voi DSLK vong don SV\n");
        printf("\n 1: Them nut vao dau danh sach");
        printf("\n 2: Them nut vao cuoi danh sach");
        printf("\n 3: Them nut vao sau mot nut khac trong danh sach");
        printf("\n 4: Xoa nut dau danh sach");
        printf("\n 5: Xoa 1 sau mot nut khac trong danh sach");
        printf("\n 6: Xóa theo id");
        printf("\n 7: Tách ds");
        printf("\n 8: Ghép ds");
        printf("\n 9: duyet ds");
        printf("\n 0: thoat");
        printf("\n Moi ban chon: ");
        int chon;
        scanf("%d", &chon);
        switch(chon){
            case 1:
                printf("Nhap so thong tin sv can them vao dau danh sach\n");
                nhap(&x);
                if(x.masv>0){
                    insert_Head(&L,x); 
                }
                break; 
            case 2:
                printf("Nhap so thong tin sv can them vao cuoi danh sach\n");
                nhap(&x);
                if(x.masv>0){
                    insert_Tail(&L,x); 
                }
                break; 
            case 3: {
                int id;
                scanf("%d", &id);
                Node *q = L.pHead;

                if(!emptyList(L)){
                    do{
                        if(q->infor.masv == id)
                            break;
                        q = q->link;
                    }while(q != L.pHead);

                    if(q->infor.masv == id){
                        nhap(&x);

                        if(x.masv > 0)
                            insert_After(&L, q, x);
                    }else{
                        printf("Khong tim thay nut\n");
                    }
                }
                break;
            }
            case 4:
                del_Head(&L); 
                break;
            case 5: {
                int id;
                printf("Nhap ma sinh vien muon xoa nut dang sau: ");
                scanf("%d", &id);
                Node *q = L.pHead;
                if(!emptyList(L)){
                    do{
                        if(q->infor.masv == id)
                            break;

                        q = q->link;

                    }while(q != L.pHead);

                    if(q->infor.masv == id){
                        del_After(&L, q);
                    }else{
                        printf("Khong tim thay nut\n");
                    }
                }
                break;
            }
            case 6:{
                printf("Nhap nut ban muon xoa");
                int id;
                scanf("%d", &id);
                del_K(&L, id); 
                break; 
            }
            case 7:
                tach(L, &L1, &L2);
                printf("Danh sach L1:\n");
                processList(L1);
                printf("Danh sach L2:\n");
                processList(L2);
                break;
            case 8:
                ghep(L1, L2, &L);
                printf("Danh sach sau khi ghep:\n");
                processList(L);
                break; 
            case 9:
                processList(L);
                break; 
            case 0:
                printf("Ket thuc");
                kt = 1; 
                break; 
        }  
    }while(kt == 0); 
    return 0; 
} 
