package structs

import (
	"testing"
)

// Helper to get a bad path
func getBadFilePath() string {
	return "/root/this_should_fail/file.txt"
}

// ==== DYNAMIC ARRAY ====
func TestDynamicArrayCoverageGaps(t *testing.T) {
	da := NewDynamicArray()
	
	// Display
	da.Display()
	da.Push("1")
	da.Display()
	
	// Error paths
	da.InsertAt(-1, "bad")
	da.InsertAt(99, "bad")
	da.Set(-1, "bad")
	da.Set(99, "bad")
	da.RemoveAt(-1)
	da.RemoveAt(99)
	
	// IO Error paths
	da.ReadFile(getBadFilePath())
	da.WriteFile(getBadFilePath())
}

// ==== LINKED LIST ====
func TestLinkedListCoverageGaps(t *testing.T) {
	ll := NewLinkedList()
	
	// Show
	ll.Show()
	
	// Error paths for empty
	ll.RemoveFront()
	ll.RemoveBack()
	ll.RemoveValue("none")
	ll.InsertBefore("none", "val")
	ll.RemoveBefore("none")
	ll.RemoveAfter("none")
	
	// With items
	ll.AddBack("1")
	ll.AddBack("2")
	ll.AddBack("3")
	ll.Show()
	
	ll.InsertBefore("1", "0") // front insertion
	ll.RemoveBefore("0") // not possible
	ll.RemoveBefore("1") // remove '0'
	ll.RemoveAfter("3") // not possible
	ll.RemoveValue("missing")
	
	// IO Error paths
	ll.ReadFile(getBadFilePath())
	ll.WriteFile(getBadFilePath())
}

// ==== DOUBLE LINKED LIST ====
func TestDoubleLinkedListCoverageGaps(t *testing.T) {
	dll := NewDoubleLinkedList()
	
	// Show
	dll.ShowForward()
	dll.ShowBackward()
	
	// Error paths for empty
	dll.RemoveFront()
	dll.RemoveBack()
	dll.RemoveAfter("none")
	dll.RemoveBefore("none")
	dll.InsertBefore("none", "val")
	dll.InsertAfter("none", "val")
	dll.RemoveValue("none")
	
	// With items
	dll.AddFront("2")
	dll.AddFront("1") // addFront with items
	dll.AddBack("3")
	dll.AddBack("4")  // addBack with items
	
	dll.ShowForward()
	dll.ShowBackward()
	
	dll.InsertBefore("1", "0") // Insert before first
	dll.InsertAfter("4", "5") // Insert after last
	
	dll.RemoveBefore("0") // not possible
	dll.RemoveBefore("1") // removes 0
	
	dll.RemoveAfter("5") // not possible
	dll.RemoveAfter("4") // removes 5
	
	dll.RemoveValue("4") // remove last
	dll.RemoveValue("1") // remove first
	dll.RemoveValue("missing")
	
	// IO Error paths
	dll.ReadFile(getBadFilePath())
	dll.WriteFile(getBadFilePath())
}

// ==== LIFO STACK ====
func TestLifoStackCoverageGaps(t *testing.T) {
	ls := NewLifoStack()
	ls.Display()
	ls.Push("1")
	ls.Display()
	
	ls.ReadFile(getBadFilePath())
	ls.WriteFile(getBadFilePath())
}

// ==== FIFO QUEUE ====
func TestFifoQueueCoverageGaps(t *testing.T) {
	fq := NewFifoQueue()
	fq.Display()
	fq.Enqueue("1")
	fq.Display()
	
	fq.ReadFile(getBadFilePath())
	fq.WriteFile(getBadFilePath())
}

// ==== BINARY TREE ====
func TestBinaryTreeCoverageGaps(t *testing.T) {
	bt := NewBinaryTree()
	
	// findMin coverage is already hit, but let's add tree file IO errors
	bt.ReadFile(getBadFilePath())
	bt.WriteFile(getBadFilePath())
}

// ==== HASH SET ====
func TestHashSetCoverageGaps(t *testing.T) {
	hs := NewHashSet()
	
	// Remove from empty bucket / wrong item
	hs.Remove("non-existent")
	hs.Add("a")
	hs.Remove("b")
	// Make a bucket collision explicitly if possible, or just ignore for now
}
