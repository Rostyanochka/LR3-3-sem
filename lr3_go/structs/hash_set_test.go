package structs

import (
	"strconv"
	"testing"
)

func TestHashSetDefaultConstructorEmpty(t *testing.T) {
	hs := NewHashSet()
	if hs.GetSize() != 0 {
		t.Errorf("Expected GetSize 0")
	}
}

func TestHashSetAddAndContains(t *testing.T) {
	hs := NewHashSet()
	hs.Add("apple")
	hs.Add("banana")

	if !hs.Contains("apple") {
		t.Errorf("Expected set to contain 'apple'")
	}
	if !hs.Contains("banana") {
		t.Errorf("Expected set to contain 'banana'")
	}
	if hs.GetSize() != 2 {
		t.Errorf("Expected GetSize 2, got %d", hs.GetSize())
	}
}

func TestHashSetAddDuplicate(t *testing.T) {
	hs := NewHashSet()
	hs.Add("hello")
	hs.Add("hello")

	if hs.GetSize() != 1 {
		t.Errorf("Expected GetSize 1, got %d", hs.GetSize())
	}
}

func TestHashSetContainsNotFound(t *testing.T) {
	hs := NewHashSet()
	hs.Add("x")
	
	if hs.Contains("y") {
		t.Errorf("Did not expect to find 'y'")
	}
}

func TestHashSetRemove(t *testing.T) {
	hs := NewHashSet()
	hs.Add("a")
	hs.Add("b")
	
	ok := hs.Remove("a")
	if !ok {
		t.Errorf("Expected Remove to return true")
	}
	if hs.Contains("a") {
		t.Errorf("Expected 'a' to be removed")
	}
	if !hs.Contains("b") {
		t.Errorf("Expected to still find 'b'")
	}
	if hs.GetSize() != 1 {
		t.Errorf("Expected size to be 1")
	}
}

func TestHashSetRemoveNotExisting(t *testing.T) {
	hs := NewHashSet()
	hs.Add("a")
	
	ok := hs.Remove("z")
	if ok {
		t.Errorf("Expected Remove to return false")
	}
	if hs.GetSize() != 1 {
		t.Errorf("Expected size to be 1")
	}
}

func TestHashSetClear(t *testing.T) {
	hs := NewHashSet()
	hs.Add("a")
	hs.Add("b")
	hs.Add("c")
	hs.Clear()
	
	if hs.GetSize() != 0 {
		t.Errorf("Expected GetSize 0")
	}
	if hs.Contains("a") {
		t.Errorf("Did not expect to find 'a'")
	}
}

func TestHashSetAutoResizeOnManyElements(t *testing.T) {
	hs := NewHashSet()
	for i := 0; i < 30; i++ {
		hs.Add("item" + strconv.Itoa(i))
	}
	
	if hs.GetSize() != 30 {
		t.Errorf("Expected size 30, got %d", hs.GetSize())
	}
	for i := 0; i < 30; i++ {
		if !hs.Contains("item" + strconv.Itoa(i)) {
			t.Errorf("Expected to find item%d", i)
		}
	}
}

func TestHashSetAddAfterRemove(t *testing.T) {
	hs := NewHashSet()
	hs.Add("key")
	hs.Remove("key")
	hs.Add("key")
	
	if !hs.Contains("key") {
		t.Errorf("Expected to find 'key'")
	}
	if hs.GetSize() != 1 {
		t.Errorf("Expected size 1")
	}
}

func TestHashSetPrintDoesNotCrash(t *testing.T) {
	hs := NewHashSet()
	hs.PrintAll() // Empty

	hs.Add("alpha")
	hs.Add("beta")
	hs.PrintAll() // With items
}
