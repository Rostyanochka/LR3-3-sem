package structs

import (
	"path/filepath"
	"testing"
)

func TestLRUCacheBasic(t *testing.T) {
	cache := NewLRUCache(2)
	cache.Clear() // test init clear
	
	cache.Put("1", "one")
	cache.Put("2", "two")
	
	val, err := cache.Get("1")
	if err != nil || val != "one" {
		t.Errorf("Get failed")
	}
	
	cache.Put("3", "three") // should evict 2
	
	if cache.Contains("2") {
		t.Errorf("Eviction failed")
	}
	if !cache.Contains("1") || !cache.Contains("3") {
		t.Errorf("Missing keys")
	}
	
	cache.Remove("1")
	if cache.Contains("1") {
		t.Errorf("Remove failed")
	}
	
	_, err = cache.Get("missing")
	if err == nil {
		t.Errorf("Expected error for missing key")
	}
	
	cache.Display()
	cache.Clear()
	cache.Display()
}

func TestLRUCacheCoverage(t *testing.T) {
	cache := NewLRUCache(0) // should fallback to 10
	if cache.capacity != 10 {
		t.Errorf("Fallback capacity failed")
	}

	if err := cache.ReadFile("/invalid/path.txt"); err == nil {
		t.Errorf("Expected read error")
	}
	if err := cache.WriteFile("/invalid/dir/path.txt"); err == nil {
		t.Errorf("Expected write error")
	}

	tmpdir := t.TempDir()
	fname := filepath.Join(tmpdir, "test.txt")
	
	cache.Put("a", "b")
	cache.Put("c", "d")
	cache.WriteFile(fname)
	
	cache2 := NewLRUCache(10)
	cache2.ReadFile(fname)
	if cache2.Size() != 2 {
		t.Errorf("IO failed")
	}
}
