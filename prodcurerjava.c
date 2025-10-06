class Buffer {
    private int data;
    private boolean empty = true;
    public synchronized void put(int val) {
        while (!empty) try { wait(); } catch (Exception e) {}
        data = val; empty = false; notifyAll();
    }
    public synchronized int get() {
        while (empty) try { wait(); } catch (Exception e) {}
        empty = true; notifyAll(); return data;
    }
}
class Producer extends Thread {
    Buffer b; Producer(Buffer b) { this.b = b; }
    public void run() { for (int i=1; i<=5; i++) b.put(i); }
}
class Consumer extends Thread {
    Buffer b; Consumer(Buffer b) { this.b = b; }
    public void run() { for (int i=1; i<=5; i++) System.out.println(b.get()); }
}
public class Main {
    public static void main(String[] args) {
        Buffer b = new Buffer();
        new Producer(b).start();
        new Consumer(b).start();
    }
}