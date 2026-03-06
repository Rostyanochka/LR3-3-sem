package structs

import (
	"os"
	"path/filepath"
	"strconv"
	"testing"
)

func TestLifoStackDefaultConstructorEmpty(t *testing.T) {
	stack := NewLifoStack()
	if !stack.IsEmpty() {
		t.Errorf("Expected stack to be empty")
	}
}

func TestLifoStackPushAndPop(t *testing.T) {
	stack := NewLifoStack()
	stack.Push("a")
	stack.Push("b")
	stack.Push("c")
	
	if val := stack.Pop(); val != "c" {
		t.Errorf("Expected 'c', got '%s'", val)
	}
	if val := stack.Pop(); val != "b" {
		t.Errorf("Expected 'b', got '%s'", val)
	}
	if val := stack.Pop(); val != "a" {
		t.Errorf("Expected 'a', got '%s'", val)
	}
	if !stack.IsEmpty() {
		t.Errorf("Expected stack to be empty")
	}
}

func TestLifoStackPushMultiple(t *testing.T) {
	stack := NewLifoStack()
	for i := 0; i < 100; i++ {
		stack.Push(strconv.Itoa(i))
	}
	
	if val := stack.Pop(); val != "99" {
		t.Errorf("Expected '99', got '%s'", val)
	}
}

func TestLifoStackPeek(t *testing.T) {
	stack := NewLifoStack()
	stack.Push("first")
	stack.Push("top")
	
	if val := stack.Peek(); val != "top" {
		t.Errorf("Expected 'top', got '%s'", val)
	}
	if val := stack.Peek(); val != "top" {
		t.Errorf("Expected second Peek to be 'top', got '%s'", val)
	}
	if stack.IsEmpty() {
		t.Errorf("Expected stack not to be empty")
	}
}

func TestLifoStackPopEmptyReturnsEmpty(t *testing.T) {
	stack := NewLifoStack()
	if val := stack.Pop(); val != "" {
		t.Errorf("Expected empty string, got '%s'", val)
	}
}

func TestLifoStackPeekEmptyReturnsEmpty(t *testing.T) {
	stack := NewLifoStack()
	if val := stack.Peek(); val != "" {
		t.Errorf("Expected empty string, got '%s'", val)
	}
}

func TestLifoStackClear(t *testing.T) {
	stack := NewLifoStack()
	stack.Push("a")
	stack.Push("b")
	stack.Clear()
	
	if !stack.IsEmpty() {
		t.Errorf("Expected stack to be empty")
	}
}

func TestLifoStackWriteAndReadFile(t *testing.T) {
	stack := NewLifoStack()
	stack.Push("bottom")
	stack.Push("middle")
	stack.Push("top")
	
	fname := filepath.Join(os.TempDir(), "stack_test.txt")
	defer os.Remove(fname)
	
	stack.WriteFile(fname)

	stack2 := NewLifoStack()
	stack2.ReadFile(fname)
	
	if stack2.IsEmpty() {
		t.Errorf("Expected stack2 not to be empty")
	}
	if val := stack2.Pop(); val != "top" {
		t.Errorf("Expected read element 'top', got '%s'", val)
	}
}
