.PHONY:gccall
gccall:
	(cd project/$(TARGET)/apps/$(PROJECT)/GCC && $(MAKE) V=$(V) -f $(APPMK) all)

.PHONY:clean-gccall
clean-gccall:
	(cd project/$(TARGET)/apps/$(PROJECT)/GCC && $(MAKE) -f $(APPMK) clean)

.PHONY:keilall
keilall:
	(cd project/$(TARGET)/apps/$(PROJECT)/ARMCC && $(MAKE) V=$(V) -f $(APPMK) all)

.PHONY:clean-keilall
clean-keilall:
	(cd project/$(TARGET)/apps/$(PROJECT)/ARMCC && $(MAKE) -f $(APPMK) cleanall)
	
.PHONY:clean
clean:
	(cd project/$(TARGET)/apps/$(PROJECT)/ARMCC && $(MAKE) -f $(APPMK) clean)

.PHONY:size
size:
	(cd project/$(TARGET)/apps/$(PROJECT)/GCC && $(MAKE) -f $(APPMK) size)
