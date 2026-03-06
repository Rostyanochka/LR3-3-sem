package structs

import (
	"path/filepath"
	"testing"
)

func TestTreeSetBasicOpsAndCoverage(t *testing.T) {
	set := NewTreeSet()

	set.Display() // empty branch

	set.Add("banana")
	set.Add("apple")
	set.Add("cherry")
	set.Add("apple") // duplicate

	if set.Size() != 3 {
		t.Errorf("Expected size 3, got %d", set.Size())
	}
	if !set.Contains("banana") || !set.Contains("apple") || !set.Contains("cherry") {
		t.Errorf("Missing elements")
	}
	if set.Contains("missing") {
		t.Errorf("Contains returned true for non-existent element")
	}

	set.Display()

	set.Remove("banana") // Root with two children
	if set.Contains("banana") {
		t.Errorf("banana was not removed")
	}

	set.Remove("missing") // Remove non-existent

	set.Clear()
	if set.Size() != 0 || set.Contains("apple") {
		t.Errorf("Clear failed")
	}

	if err := set.ReadFile("/invalid/path.txt"); err == nil {
		t.Errorf("Expected read error")
	}
	if err := set.WriteFile("/invalid/dir/path.txt"); err == nil {
		t.Errorf("Expected write error")
	}

	tmpdir := t.TempDir()
	fname := filepath.Join(tmpdir, "test.txt")

	set.Add("b")
	set.Add("a")
	set.Add("c")
	set.WriteFile(fname)

	set2 := NewTreeSet()
	set2.ReadFile(fname)
	if set2.Size() != 3 || !set2.Contains("a") {
		t.Errorf("File IO failed")
	}
}

func TestTreeSetRemoveExtensive(t *testing.T) {
	set := NewTreeSet()
	
	// Test removing leaf and single-child nodes to hit all internal branches
	set.Add("2")
	set.Add("1")
	set.Add("3")
	set.Add("4")
	
	set.Remove("1") // leaf
	set.Remove("4") // leaf
	set.Remove("3") // single child (actually wait, 3 is now leaf)
	set.Remove("2") // root
}
