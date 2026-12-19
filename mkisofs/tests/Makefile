all-tests tests:	test-hfs
	echo Tests passed.

test-hfs:
	cd hfs && for i in *.sh; do echo Running test hfs/$$i; $(SHELL) $$i; done
