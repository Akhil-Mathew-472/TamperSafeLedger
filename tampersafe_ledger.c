#include <stdio.h>
#include <openssl/sha.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define HASH_SIZE 65

typedef struct Block{
	int index;
	char prevHash[HASH_SIZE];
	char hash[HASH_SIZE];
	char data[256];
	time_t timestamp;
	struct Block* prev;
} Block;

Block* blockchain=NULL;

// Convert binary hash to hex string
void hash_to_string(unsigned char hash[SHA256_DIGEST_LENGTH], char outputBuffer[HASH_SIZE]){
	for (int i=0;i<SHA256_DIGEST_LENGTH;i++){
		sprintf(outputBuffer+(i*2), "%02x", hash[i]);
	}
	outputBuffer[64]='\0';
}

void calculate_hash(Block* block, char output[HASH_SIZE]){
	char input[512];
	unsigned char hash[SHA256_DIGEST_LENGTH];
	
	sprintf(input, "%d%s%s%ld", block->index, block->prevHash, block->data, block->timestamp);
	
	SHA256((unsigned char*)input, strlen(input), hash);
	
	hash_to_string(hash, output);
}

void create_genesis_block(){
	Block* genesis=(Block*)malloc(sizeof(Block));
	
	if (!genesis) {
	    perror("Memory allocation failed");
	    exit(1);
	}
	
	genesis->index=0;
	strcpy(genesis->prevHash, "0");
	strcpy(genesis->data, "Genesis Block");
	genesis->timestamp=time(NULL);
	genesis->prev=NULL;
	
	calculate_hash(genesis, genesis->hash);
	
	blockchain=genesis;
	
	printf("Index: %d\n", genesis->index);
	printf("Hash: %s\n", genesis->hash);
}

Block* get_last_block(){
	return blockchain;
}

Block* get_block_by_index(int index){
	Block* current= get_last_block();
	
	while (current->index!=0){
		if (current->index==index){
			return current;
		}
		current=current->prev;
	}
	
	return NULL; //Block not found
}

void add_block(const char* data){
	Block* new_block=(Block*)malloc(sizeof(Block));
	
	if (!new_block) {
	    perror("Memory allocation failed");
	    exit(1);
	}

	Block* last_block=blockchain;
	
	new_block->index=blockchain->index+1;
	
	strcpy(new_block->prevHash, blockchain->hash);
	strcpy(new_block->data, data);
	new_block->timestamp=time(NULL);
	calculate_hash(new_block, new_block->hash);
	
	new_block->prev=blockchain;
	blockchain=new_block;
	
	printf("Index: %d\n", blockchain->index);
	printf("Hash: %s\n", blockchain->hash);
}

int is_chain_valid(){
	if (blockchain==0){
		return 0;
	}
	
	Block* curr=blockchain;
	
	char recalculated_hash[HASH_SIZE];
	
	while (curr->index!=0){
		calculate_hash(curr, recalculated_hash);
		
		if (strcmp(curr->hash, recalculated_hash)!=0){
			printf("Invalid blockchain!!!!\n\n");
			printf("Hash of block expected to be stored in block %d: %s\n", curr->index, recalculated_hash);
			printf("Hash of block actually stored: %s\n", curr->hash);
			
			return 0;
		}
		
		if (strcmp(curr->prev->hash, curr->prevHash) != 0) {
			printf("Chain link broken between Block %d and Block %d!\n", curr->prev->index, curr->index);
			printf("Hash of block %d stored in %d: %s\n", curr->prev->index, curr->index, curr->prevHash);
			printf("Hash of block %d: %s\n", curr->prev->index, curr->prev->hash);
			return 0;
		}
		
		curr=curr->prev;
        }
        
        return 1;
}

void print_blockchain(){
	Block* curr=blockchain;
	
	if (blockchain!=NULL){
		printf("Start of blockchain==========================================================================================================================\n");
		while (curr->index>0){
			printf("%d\t%ld\t%s\t%s\n", curr->index, curr->timestamp, curr->hash, curr->data);			
			curr=curr->prev;
		}
	}
	printf("End of blockchain============================================================================================================================\n\n");
}

int main(){
	printf("Creating genesis block....\n");
	create_genesis_block();
	
	int ch=0;
	
	while (ch==0 || ch==1 || ch==2 || ch==3 || ch==4){
		printf("\n1. Add new block\n");
		printf("2. Display all blocks\n");
		printf("3. Verify Chain Integrity\n");
		printf("4. Display a particular transaction\n");
		printf("5. Exit\n\n");
		
		scanf("%d", &ch);
		getchar();
		
		switch (ch){
			case 1:
				char buffer[256];
				printf("Enter data for new block:\n");
				fgets(buffer, sizeof(buffer), stdin);
				add_block(buffer);
				break;
			case 2:
				print_blockchain();
				break;
			case 3:
				if (is_chain_valid()==0){
					printf("==================Chain Integrity test failed==================\n");
				}
				else{
					printf("==================Chain Integrity test passed==================\n");
				}
				break;
			case 4:
				int n;
				printf("Enter transcaction to view: ");
				scanf("%d", &n);
				Block* curr=get_block_by_index(n);
				if (curr == NULL) {
				    printf("Transaction not found\n");
				    break;
				}
				printf("\n\nIndex: %d\nTimestamp: %ld\n Transaction: %s\n Hash: %s\n\n", curr->index, curr->timestamp, curr->data, curr->hash);
				break;
			default:
				ch=5;
		}
	}
	
	while (blockchain) {
	    Block* temp = blockchain;
	    blockchain = blockchain->prev;
	    free(temp);
	}	
	return 0;
}
