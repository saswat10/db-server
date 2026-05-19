all:
	$(MAKE) -C tree
	$(MAKE) -C cache22

clean:
	$(MAKE) -C tree clean
	$(MAKE) -C cache22 clean

.PHONY: all clean
