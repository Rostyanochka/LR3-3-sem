package structs

import (
	"os"
	"path/filepath"
	"strconv"
	"testing"
)

func TestFifoQueueDefaultConstructorEmpty(t *testing.T) {
	queue := NewFifoQueue()
	if !queue.IsEmpty() {
		t.Errorf("Expected queue to be empty")
	}
}

func TestFifoQueueEnqueueAndDequeue(t *testing.T) {
	queue := NewFifoQueue()
	queue.Enqueue("first")
	queue.Enqueue("second")
	queue.Enqueue("third")
	
	if val := queue.Dequeue(); val != "first" {
		t.Errorf("Expected 'first', got '%s'", val)
	}
	if val := queue.Dequeue(); val != "second" {
		t.Errorf("Expected 'second', got '%s'", val)
	}
	if val := queue.Dequeue(); val != "third" {
		t.Errorf("Expected 'third', got '%s'", val)
	}
	if !queue.IsEmpty() {
		t.Errorf("Expected queue to be empty")
	}
}

func TestFifoQueueFifoOrder(t *testing.T) {
	queue := NewFifoQueue()
	for i := 1; i <= 5; i++ {
		queue.Enqueue(strconv.Itoa(i))
	}
	for i := 1; i <= 5; i++ {
		expected := strconv.Itoa(i)
		if val := queue.Dequeue(); val != expected {
			t.Errorf("Expected '%s', got '%s'", expected, val)
		}
	}
}

func TestFifoQueueFront(t *testing.T) {
	queue := NewFifoQueue()
	queue.Enqueue("a")
	queue.Enqueue("b")
	
	if val := queue.Front(); val != "a" {
		t.Errorf("Expected 'a', got '%s'", val)
	}
	if val := queue.Front(); val != "a" {
		t.Errorf("Expected second Front() to be 'a', got '%s'", val)
	}
	if queue.IsEmpty() {
		t.Errorf("Expected queue not to be empty")
	}
}

func TestFifoQueueDequeueEmptyReturnsEmpty(t *testing.T) {
	queue := NewFifoQueue()
	if val := queue.Dequeue(); val != "" {
		t.Errorf("Expected empty string, got '%s'", val)
	}
}

func TestFifoQueueFrontEmptyReturnsEmpty(t *testing.T) {
	queue := NewFifoQueue()
	if val := queue.Front(); val != "" {
		t.Errorf("Expected empty string, got '%s'", val)
	}
}

func TestFifoQueueClear(t *testing.T) {
	queue := NewFifoQueue()
	queue.Enqueue("a")
	queue.Enqueue("b")
	queue.Clear()
	
	if !queue.IsEmpty() {
		t.Errorf("Expected queue to be empty")
	}
}

func TestFifoQueueEnqueueAfterClear(t *testing.T) {
	queue := NewFifoQueue()
	queue.Enqueue("a")
	queue.Clear()
	queue.Enqueue("b")
	
	if val := queue.Dequeue(); val != "b" {
		t.Errorf("Expected 'b', got '%s'", val)
	}
}

func TestFifoQueueWriteAndReadFile(t *testing.T) {
	queue := NewFifoQueue()
	queue.Enqueue("x")
	queue.Enqueue("y")
	queue.Enqueue("z")
	
	fname := filepath.Join(os.TempDir(), "queue_test.txt")
	defer os.Remove(fname)
	
	queue.WriteFile(fname)

	queue2 := NewFifoQueue()
	queue2.ReadFile(fname)
	
	if queue2.IsEmpty() {
		t.Errorf("Expected queue2 not to be empty")
	}
	if val := queue2.Dequeue(); val != "x" {
		t.Errorf("Expected first element 'x', got '%s'", val)
	}
}
