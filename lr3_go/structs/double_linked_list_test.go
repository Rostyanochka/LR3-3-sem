package structs

import (
	"os"
	"path/filepath"
	"testing"
)

func TestDoubleLinkedListDefaultConstructorEmpty(t *testing.T) {
	list := NewDoubleLinkedList()
	if !list.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestDoubleLinkedListAddFrontAndBack(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("b")
	list.AddFront("a")
	list.AddBack("c")
	
	if !list.Contains("a") {
		t.Errorf("Expected list to contain 'a'")
	}
	if !list.Contains("b") {
		t.Errorf("Expected list to contain 'b'")
	}
	if !list.Contains("c") {
		t.Errorf("Expected list to contain 'c'")
	}
}

func TestDoubleLinkedListRemoveFront(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("a")
	list.AddBack("b")
	list.RemoveFront()
	
	if list.Contains("a") {
		t.Errorf("Expected list not to contain 'a'")
	}
	if !list.Contains("b") {
		t.Errorf("Expected list to contain 'b'")
	}
}

func TestDoubleLinkedListRemoveBack(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("a")
	list.AddBack("b")
	list.RemoveBack()
	
	if !list.Contains("a") {
		t.Errorf("Expected list to contain 'a'")
	}
	if list.Contains("b") {
		t.Errorf("Expected list not to contain 'b'")
	}
}

func TestDoubleLinkedListRemoveFrontSingleElement(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("x")
	list.RemoveFront()
	
	if !list.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestDoubleLinkedListRemoveBackSingleElement(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("x")
	list.RemoveBack()
	
	if !list.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestDoubleLinkedListInsertAfter(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("a")
	list.AddBack("c")
	ok := list.InsertAfter("a", "b")
	
	if !ok {
		t.Errorf("Expected InsertAfter to return true")
	}
	if !list.Contains("b") {
		t.Errorf("Expected list to contain 'b'")
	}
}

func TestDoubleLinkedListInsertAfterNotExists(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("x")
	ok := list.InsertAfter("z", "y")
	
	if ok {
		t.Errorf("Expected InsertAfter to return false")
	}
}

func TestDoubleLinkedListInsertBefore(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("b")
	list.AddBack("c")
	ok := list.InsertBefore("b", "a")
	
	if !ok {
		t.Errorf("Expected InsertBefore to return true")
	}
	if !list.Contains("a") {
		t.Errorf("Expected list to contain 'a'")
	}
}

func TestDoubleLinkedListInsertBeforeNotExists(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("x")
	ok := list.InsertBefore("z", "y")
	
	if ok {
		t.Errorf("Expected InsertBefore to return false")
	}
}

func TestDoubleLinkedListRemoveAfter(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("a")
	list.AddBack("b")
	list.AddBack("c")
	ok := list.RemoveAfter("a")
	
	if !ok {
		t.Errorf("Expected RemoveAfter to return true")
	}
	if list.Contains("b") {
		t.Errorf("Expected list not to contain 'b'")
	}
	if !list.Contains("c") {
		t.Errorf("Expected list to contain 'c'")
	}
}

func TestDoubleLinkedListRemoveBefore(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("a")
	list.AddBack("b")
	list.AddBack("c")
	ok := list.RemoveBefore("c")
	
	if !ok {
		t.Errorf("Expected RemoveBefore to return true")
	}
	if list.Contains("b") {
		t.Errorf("Expected list not to contain 'b'")
	}
	if !list.Contains("a") {
		t.Errorf("Expected list to contain 'a'")
	}
}

func TestDoubleLinkedListRemoveValue(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("a")
	list.AddBack("b")
	list.AddBack("a") // Duplicate
	list.AddBack("c")
	list.RemoveValue("a")
	
	if list.Contains("a") {
		t.Errorf("Expected list not to contain 'a'")
	}
	if !list.Contains("b") {
		t.Errorf("Expected list to contain 'b'")
	}
	if !list.Contains("c") {
		t.Errorf("Expected list to contain 'c'")
	}
}

func TestDoubleLinkedListContains(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("hello")
	
	if !list.Contains("hello") {
		t.Errorf("Expected Contains to be true")
	}
	if list.Contains("world") {
		t.Errorf("Expected Contains to be false")
	}
}

func TestDoubleLinkedListClear(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("a")
	list.AddBack("b")
	list.Clear()
	
	if !list.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestDoubleLinkedListWriteAndReadFile(t *testing.T) {
	list := NewDoubleLinkedList()
	list.AddBack("alpha")
	list.AddBack("beta")
	
	fname := filepath.Join(os.TempDir(), "dll_test.txt")
	defer os.Remove(fname)
	
	list.WriteFile(fname)

	list2 := NewDoubleLinkedList()
	list2.ReadFile(fname)
	
	if !list2.Contains("alpha") {
		t.Errorf("Expected list2 to contain 'alpha'")
	}
	if !list2.Contains("beta") {
		t.Errorf("Expected list2 to contain 'beta'")
	}
}
