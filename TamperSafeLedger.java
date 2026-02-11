import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.time.Instant;
import java.util.Scanner;

class Block {
	int index;
	String prevHash;
	String hash;
	String data;
	long timestamp;
	Block prev;
	
	public Block(int index, String prevHash, String data, long timestamp){
		this.index=index;
		this.prevHash=prevHash;
		this.hash="";
		this.data=data;
		this.timestamp=timestamp;
		this.prev=null;
	}
}

public class TamperSafeLedger{
	private static Block blockchain=null;
	
	private static String hashToString(byte[] hash){
		StringBuilder hexString=new StringBuilder();
		for (byte b: hash){
			String hex=Integer.toHexString(0xff & b);
			if (hex.length()==1){
				hexString.append('0');
			}
			hexString.append(hex);
		}
		return hexString.toString();
	}
	
	private static String calculateHash(Block block){
		try {
			String input=String.format("%d%s%s%d",
				block.index,
				block.prevHash,
				block.data,
				block.timestamp);
			
			MessageDigest digest=MessageDigest.getInstance("SHA-256");
			byte[] hash=digest.digest(input.getBytes());
			return hashToString(hash);
		}
		catch(NoSuchAlgorithmException e) {
			throw new RuntimeException("SHA-256 not found\n", e);
		}
	}
	
	private static void createGenesisBlock(){
		Block genesis=new Block(0, "0", "Genesis Block", Instant.now().getEpochSecond());
		genesis.hash=calculateHash(genesis);
		blockchain=genesis;
		
		System.out.println("Index: "+genesis.index);
		System.out.println("Hash: "+genesis.hash);
	}
	
	private static Block getLastBlock(){
		return blockchain;
	}
	
	private static Block getBlockByIndex(int index){
		Block curr=getLastBlock();
		
		while (curr!=null){
			if (curr.index==index){
				return curr;
			}
			curr=curr.prev;
		}
		
		return null; //Block not found
	}
	
	private static void addNewBlock(String data){
		Block newBlock=new Block(
			blockchain.index+1,
			blockchain.hash,
			data,
			Instant.now().getEpochSecond()
		);
		
		newBlock.hash=calculateHash(newBlock);
		newBlock.prev=blockchain;
		blockchain=newBlock;
		
		System.out.println("Index: "+blockchain.index);
		System.out.println("Hash: "+blockchain.hash);
	}
	
	private static boolean isChainValid(){
		if (blockchain==null){
			return false;
		}
		
		Block curr=blockchain;
		
		while (curr.index!=0){
			String recalculatedHash=calculateHash(curr);
			
			if (!curr.hash.equals(recalculatedHash)){
				System.out.println("Invalid blockchain!!!!\n");
				System.out.printf("Hash of block expected to be stored in block %d: %s%n", curr.index, recalculatedHash);
				System.out.printf("Hash of block actually stored: %s%n", curr.hash);
				return false;
			}
			
			if (!curr.prev.hash.equals(curr.prevHash)){
				System.out.printf("Chain link broken between Block %d and Block %d!%n", curr.prev.index, curr.index);
				System.out.printf("Hash of block %d stored in %d: %s%n", curr.prev.index, curr.index, curr.prevHash);
				System.out.printf("Hash of block %d: %s%n", curr.prev.index, curr.prev.hash);
				return false;
			}
			
			curr=curr.prev;
		}
		
		return true;
	}
	
	private static void printBlockchain(){
		Block curr=blockchain;
		
		System.out.println("=========================================================================================================================");
		
		while (curr!=null){
			System.out.printf("%d\t%d\t%s\t%s%n", curr.index, curr.timestamp, curr.hash, curr.data);
			curr=curr.prev;
		}
		
		System.out.println("=========================================================================================================================");
	}
	
	public static void main(String args[]){
		Scanner scanner=new Scanner(System.in);
		
		System.out.println("Creating Genesis Block...");
		createGenesisBlock();
		
		int ch=0;
		
		while (ch>=0 && ch<=4){
			System.out.println("\n1. Add new block");
			System.out.println("2. Display all blocks");
			System.out.println("3. Verify Chain Integrity");
			System.out.println("4. Display a particular transaction");
			System.out.println("5. Exit\n");
			ch=scanner.nextInt();
			scanner.nextLine();
			
			switch (ch) {
				
				case 1:
					System.out.println("Enter data for new block:");
					String buffer=scanner.nextLine();
					addNewBlock(buffer);
					break;
					
				case 2:
					printBlockchain();
					break;
					
				case 3:
					if (!isChainValid()){
						System.out.println("=====================Chain Integrity test failed=====================");
					}
					else{
						System.out.println("=====================Chain Integrity test passed=====================");
					}
					break;
					
				case 4:
					System.out.println("Enter Transaction ID:");
					int n=scanner.nextInt();
					scanner.nextLine();
					Block curr=getBlockByIndex(n);
					if (curr==null){
						System.out.println("Transaction ID not found");						
					}
					else{
						System.out.printf("\n\nIndex: %d%nTimestamp: %d%n Transaction: %s%n Hash: %s%n%n", curr.index, curr.timestamp, curr.data, curr.hash);
					}
					
					break;
				default:
					ch=5;
			}
		}
		
		scanner.close();
		System.out.println("Exiting....");
	}
}
