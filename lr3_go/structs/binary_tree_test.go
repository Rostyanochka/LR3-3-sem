package structs

import (
	"os"
	"path/filepath"
	"testing"
)

func TestBinaryTreeDefaultConstructor(t *testing.T) {
	tree := NewBinaryTree()
	// An empty tree is considered full in this implementation
	if !tree.IsFull() {
		t.Errorf("Expected empty tree to be considered full")
	}
}

func TestBinaryTreeInsertAndSearch(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(5)
	tree.Insert(3)
	tree.Insert(7)
	
	if !tree.Search(5) { t.Errorf("Expected to find 5") }
	if !tree.Search(3) { t.Errorf("Expected to find 3") }
	if !tree.Search(7) { t.Errorf("Expected to find 7") }
}

func TestBinaryTreeSearchNotFound(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(10)
	
	if tree.Search(99) {
		t.Errorf("Did not expect to find 99")
	}
}

func TestBinaryTreeInsertDuplicate(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(5)
	tree.Insert(5) // Duplicates should be ignored
	
	if !tree.Search(5) {
		t.Errorf("Expected to find 5")
	}
}

func TestBinaryTreeRemoveLeaf(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(5)
	tree.Insert(3)
	tree.Insert(7)
	tree.Remove(3)
	
	if tree.Search(3) { t.Errorf("Expected 3 to be removed") }
	if !tree.Search(5) { t.Errorf("Expected to find 5") }
	if !tree.Search(7) { t.Errorf("Expected to find 7") }
}

func TestBinaryTreeRemoveNodeWithOneChild(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(5)
	tree.Insert(3)
	tree.Insert(2) 
	tree.Remove(3)
	
	if tree.Search(3) { t.Errorf("Expected 3 to be removed") }
	if !tree.Search(2) { t.Errorf("Expected 2 to be adopted") }
}

func TestBinaryTreeRemoveNodeWithTwoChildren(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(5)
	tree.Insert(3)
	tree.Insert(7)
	tree.Insert(6)
	tree.Insert(8)
	tree.Remove(7) 
	
	if tree.Search(7) { t.Errorf("Expected 7 to be removed") }
	if !tree.Search(5) { t.Errorf("Expected to find 5") }
	if !tree.Search(6) { t.Errorf("Expected to find 6") }
	if !tree.Search(8) { t.Errorf("Expected to find 8") }
}

func TestBinaryTreeRemoveRoot(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(5)
	tree.Remove(5)
	
	if tree.Search(5) {
		t.Errorf("Expected 5 to be removed")
	}
}

func TestBinaryTreeRemoveNotExisting(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(5)
	tree.Remove(99) 
	
	if !tree.Search(5) {
		t.Errorf("Expected to find 5")
	}
}

func TestBinaryTreeIsFullTrue(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(5)
	tree.Insert(3)
	tree.Insert(7)
	
	if !tree.IsFull() {
		t.Errorf("Expected tree to be full")
	}
}

func TestBinaryTreeIsFullFalse(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(5)
	tree.Insert(3) 
	
	if tree.IsFull() {
		t.Errorf("Expected tree not to be full")
	}
}

func TestBinaryTreePrintDoesNotCrash(t *testing.T) {
	tree := NewBinaryTree()
	values := []int{5, 3, 7, 1, 4, 6, 8}
	for _, v := range values {
		tree.Insert(v)
	}
	
	tree.PrintInOrder()
	tree.PrintStructure()
	tree.PrintNodesWithTwoChildren()
}

func TestBinaryTreeClear(t *testing.T) {
	tree := NewBinaryTree()
	tree.Insert(1)
	tree.Insert(2)
	tree.Insert(3)
	tree.Clear()
	
	if tree.Search(1) { t.Errorf("Expected 1 to be removed") }
	if tree.Search(2) { t.Errorf("Expected 2 to be removed") }
	if !tree.IsFull() { t.Errorf("Expected empty tree to be full") }
}

func TestBinaryTreeWriteAndReadFile(t *testing.T) {
	tree := NewBinaryTree()
	values := []int{5, 3, 7, 1, 4}
	for _, v := range values {
		tree.Insert(v)
	}

	fname := filepath.Join(os.TempDir(), "tree_test.txt")
	defer os.Remove(fname)
	
	tree.WriteFile(fname)

	tree2 := NewBinaryTree()
	tree2.ReadFile(fname)

	if !tree2.Search(1) { t.Errorf("Expected to find 1") }
	if !tree2.Search(3) { t.Errorf("Expected to find 3") }
	if !tree2.Search(4) { t.Errorf("Expected to find 4") }
	if !tree2.Search(5) { t.Errorf("Expected to find 5") }
	if !tree2.Search(7) { t.Errorf("Expected to find 7") }
}

func TestBinaryTreeLargeInsertAndSearch(t *testing.T) {
	tree := NewBinaryTree()
	for i := 1; i <= 100; i++ {
		tree.Insert(i)
	}
	for i := 1; i <= 100; i++ {
		if !tree.Search(i) {
			t.Errorf("Expected to find %d", i)
		}
	}
	if tree.Search(0) { t.Errorf("Did not expect to find 0") }
	if tree.Search(101) { t.Errorf("Did not expect to find 101") }
}
