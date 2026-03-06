package structs

import (
	"os"
	"path/filepath"
	"strconv"
	"testing"
)

func TestDynamicArrayDefaultConstructor(t *testing.T) {
	arr := NewDynamicArray()
	if arr.Size() != 0 {
		t.Errorf("Expected size 0, got %d", arr.Size())
	}
	if !arr.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestDynamicArrayCustomSizeConstructor(t *testing.T) {
	arr := NewDynamicArray(20)
	if arr.Size() != 0 {
		t.Errorf("Expected size 0, got %d", arr.Size())
	}
	if !arr.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestDynamicArrayPushAndGet(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("hello")
	arr.Push("world")
	
	if arr.Size() != 2 {
		t.Errorf("Expected size 2, got %d", arr.Size())
	}
	if arr.Get(0) != "hello" {
		t.Errorf("Expected get(0) to be 'hello', got '%s'", arr.Get(0))
	}
	if arr.Get(1) != "world" {
		t.Errorf("Expected get(1) to be 'world', got '%s'", arr.Get(1))
	}
}

func TestDynamicArrayPushManyAutoResize(t *testing.T) {
	arr := NewDynamicArray(2)
	for i := 0; i < 20; i++ {
		arr.Push(strconv.Itoa(i))
	}
	
	if arr.Size() != 20 {
		t.Errorf("Expected size 20, got %d", arr.Size())
	}
	if arr.Get(0) != "0" {
		t.Errorf("Expected get(0) to be '0', got '%s'", arr.Get(0))
	}
	if arr.Get(19) != "19" {
		t.Errorf("Expected get(19) to be '19', got '%s'", arr.Get(19))
	}
}

func TestDynamicArrayInsertAtFront(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("b")
	arr.Push("c")
	arr.InsertAt(0, "a")
	
	if arr.Get(0) != "a" {
		t.Errorf("Expected get(0) to be 'a', got '%s'", arr.Get(0))
	}
	if arr.Get(1) != "b" {
		t.Errorf("Expected get(1) to be 'b', got '%s'", arr.Get(1))
	}
	if arr.Size() != 3 {
		t.Errorf("Expected size 3, got %d", arr.Size())
	}
}

func TestDynamicArrayInsertAtMiddle(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("a")
	arr.Push("c")
	arr.InsertAt(1, "b")
	
	if arr.Get(1) != "b" {
		t.Errorf("Expected get(1) to be 'b', got '%s'", arr.Get(1))
	}
	if arr.Get(2) != "c" {
		t.Errorf("Expected get(2) to be 'c', got '%s'", arr.Get(2))
	}
}

func TestDynamicArrayInsertAtEnd(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("a")
	arr.InsertAt(1, "b")
	
	if arr.Get(1) != "b" {
		t.Errorf("Expected get(1) to be 'b', got '%s'", arr.Get(1))
	}
	if arr.Size() != 2 {
		t.Errorf("Expected size 2, got %d", arr.Size())
	}
}

func TestDynamicArrayRemoveAtFront(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("a")
	arr.Push("b")
	arr.Push("c")
	arr.RemoveAt(0)
	
	if arr.Get(0) != "b" {
		t.Errorf("Expected get(0) to be 'b', got '%s'", arr.Get(0))
	}
	if arr.Size() != 2 {
		t.Errorf("Expected size 2, got %d", arr.Size())
	}
}

func TestDynamicArrayRemoveAtMiddle(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("a")
	arr.Push("b")
	arr.Push("c")
	arr.RemoveAt(1)
	
	if arr.Get(0) != "a" {
		t.Errorf("Expected get(0) to be 'a', got '%s'", arr.Get(0))
	}
	if arr.Get(1) != "c" {
		t.Errorf("Expected get(1) to be 'c', got '%s'", arr.Get(1))
	}
	if arr.Size() != 2 {
		t.Errorf("Expected size 2, got %d", arr.Size())
	}
}

func TestDynamicArrayRemoveAtLast(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("a")
	arr.Push("b")
	arr.RemoveAt(1)
	
	if arr.Size() != 1 {
		t.Errorf("Expected size 1, got %d", arr.Size())
	}
	if arr.Get(0) != "a" {
		t.Errorf("Expected get(0) to be 'a', got '%s'", arr.Get(0))
	}
}

func TestDynamicArraySet(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("old")
	arr.Set(0, "new")
	
	if arr.Get(0) != "new" {
		t.Errorf("Expected get(0) to be 'new', got '%s'", arr.Get(0))
	}
}

func TestDynamicArrayClear(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("a")
	arr.Push("b")
	arr.Clear()
	
	if arr.Size() != 0 {
		t.Errorf("Expected size 0, got %d", arr.Size())
	}
	if !arr.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestDynamicArrayIsEmptyAfterRemove(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("x")
	arr.RemoveAt(0)
	
	if !arr.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestDynamicArrayGetOutOfBoundsReturnsEmpty(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("a")
	
	// Assuming os.Stderr handles the "ОШИБКА", get should return ""
	r1 := arr.Get(5)
	r2 := arr.Get(-1)
	
	if r1 != "" {
		t.Errorf("Expected r1 to be '', got '%s'", r1)
	}
	if r2 != "" {
		t.Errorf("Expected r2 to be '', got '%s'", r2)
	}
}

func TestDynamicArrayWriteAndReadFile(t *testing.T) {
	arr := NewDynamicArray()
	arr.Push("alpha")
	arr.Push("beta")
	arr.Push("gamma")

	fname := filepath.Join(os.TempDir(), "da_test.txt")
	defer os.Remove(fname)
	
	arr.WriteFile(fname)

	arr2 := NewDynamicArray()
	arr2.ReadFile(fname)

	if arr2.Size() != 3 {
		t.Errorf("Expected arr2 size 3, got %d", arr2.Size())
	}
	if arr2.Get(0) != "alpha" {
		t.Errorf("Expected arr2 get(0) to be 'alpha', got '%s'", arr2.Get(0))
	}
	if arr2.Get(1) != "beta" {
		t.Errorf("Expected arr2 get(1) to be 'beta', got '%s'", arr2.Get(1))
	}
	if arr2.Get(2) != "gamma" {
		t.Errorf("Expected arr2 get(2) to be 'gamma', got '%s'", arr2.Get(2))
	}
}
