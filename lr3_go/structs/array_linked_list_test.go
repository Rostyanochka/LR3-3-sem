package structs

import (
	"path/filepath"
	"testing"
)

func TestArrayLinkedListBasicOps(t *testing.T) {
	list := NewArrayLinkedList()
	list.AddBack("b")
	list.AddFront("a")
	list.AddBack("c")

	if list.Size() != 3 {
		t.Errorf("Expected size 3, got %d", list.Size())
	}

	if !list.Contains("a") || !list.Contains("c") {
		t.Errorf("Missing elements")
	}

	list.Remove("a")
	if list.Contains("a") {
		t.Errorf("Element was not removed")
	}
	
	list.Remove("missing")
	
	list.Clear()
	if list.Size() != 0 {
		t.Errorf("List should be empty")
	}
}

func TestArrayLinkedListFreeNode(t *testing.T) {
	list := NewArrayLinkedList()
	list.AddBack("1")
	list.AddBack("2")
	list.Remove("1")
	list.AddBack("3")
	if list.Size() != 2 || !list.Contains("2") || !list.Contains("3") {
		t.Errorf("Free node was not reused correctly")
	}
}

func TestArrayLinkedListCoverage(t *testing.T) {
	list := NewArrayLinkedList()
	list.Display() // Empty display
	list.AddFront("1")
	list.Display()

	if err := list.ReadFile("/invalid/path.txt"); err == nil {
		t.Errorf("Expected error on invalid read")
	}

	if err := list.WriteFile("/invalid/dir/path.txt"); err == nil {
		t.Errorf("Expected error on invalid write")
	}

	tmpdir := t.TempDir()
	fname := filepath.Join(tmpdir, "test.txt")
	list.WriteFile(fname)
	
	list2 := NewArrayLinkedList()
	list2.ReadFile(fname)
	if !list2.Contains("1") {
		t.Errorf("Read/write failed")
	}
}
