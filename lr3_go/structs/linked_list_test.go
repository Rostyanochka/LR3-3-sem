package structs

import (
	"os"
	"path/filepath"
	"testing"
)

func TestLinkedListDefaultConstructorEmpty(t *testing.T) {
	list := NewLinkedList()
	if !list.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestLinkedListAddFront(t *testing.T) {
	list := NewLinkedList()
	list.AddFront("b")
	list.AddFront("a")
	
	if !list.Contains("a") {
		t.Errorf("Expected list to contain 'a'")
	}
	if !list.Contains("b") {
		t.Errorf("Expected list to contain 'b'")
	}
}

func TestLinkedListAddBack(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("first")
	list.AddBack("second")
	
	if !list.Contains("first") {
		t.Errorf("Expected list to contain 'first'")
	}
	if !list.Contains("second") {
		t.Errorf("Expected list to contain 'second'")
	}
}

func TestLinkedListInsertAfterExists(t *testing.T) {
	list := NewLinkedList()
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

func TestLinkedListInsertAfterNotExists(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("x")
	ok := list.InsertAfter("z", "y")
	
	if ok {
		t.Errorf("Expected InsertAfter to return false")
	}
}

func TestLinkedListInsertBeforeExists(t *testing.T) {
	list := NewLinkedList()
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

func TestLinkedListInsertBeforeNotExists(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("x")
	ok := list.InsertBefore("z", "y")
	
	if ok {
		t.Errorf("Expected InsertBefore to return false")
	}
}

func TestLinkedListRemoveFront(t *testing.T) {
	list := NewLinkedList()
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

func TestLinkedListRemoveBack(t *testing.T) {
	list := NewLinkedList()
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

func TestLinkedListRemoveFrontOnSingleElement(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("only")
	list.RemoveFront()
	
	if !list.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestLinkedListRemoveBackOnSingleElement(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("only")
	list.RemoveBack()
	
	if !list.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestLinkedListRemoveValue(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("a")
	list.AddBack("b")
	list.AddBack("c")
	list.RemoveValue("b")
	
	if list.Contains("b") {
		t.Errorf("Expected list not to contain 'b'")
	}
	if !list.Contains("a") {
		t.Errorf("Expected list to contain 'a'")
	}
	if !list.Contains("c") {
		t.Errorf("Expected list to contain 'c'")
	}
}

func TestLinkedListRemoveValueNotPresent(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("a")
	list.RemoveValue("x")
	
	if !list.Contains("a") {
		t.Errorf("Expected list to contain 'a'")
	}
}

func TestLinkedListRemoveAfter(t *testing.T) {
	list := NewLinkedList()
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
}

func TestLinkedListRemoveBefore(t *testing.T) {
	list := NewLinkedList()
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
}

func TestLinkedListContainsTrue(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("hello")
	
	if !list.Contains("hello") {
		t.Errorf("Expected Contains to be true")
	}
}

func TestLinkedListContainsFalse(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("hello")
	
	if list.Contains("world") {
		t.Errorf("Expected Contains to be false")
	}
}

func TestLinkedListClear(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("a")
	list.AddBack("b")
	list.Clear()
	
	if !list.IsEmpty() {
		t.Errorf("Expected IsEmpty to be true")
	}
}

func TestLinkedListWriteAndReadFile(t *testing.T) {
	list := NewLinkedList()
	list.AddBack("one")
	list.AddBack("two")
	list.AddBack("three")

	fname := filepath.Join(os.TempDir(), "ll_test.txt")
	defer os.Remove(fname)
	
	list.WriteFile(fname)

	list2 := NewLinkedList()
	list2.ReadFile(fname)

	if !list2.Contains("one") {
		t.Errorf("Expected list2 to contain 'one'")
	}
	if !list2.Contains("two") {
		t.Errorf("Expected list2 to contain 'two'")
	}
	if !list2.Contains("three") {
		t.Errorf("Expected list2 to contain 'three'")
	}
}
