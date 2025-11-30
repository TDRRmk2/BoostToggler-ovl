
.PHONY: all clean

all:
	@$(MAKE) -C Overlay/
	@mkdir -p Out/switch/.overlays
	@cp Overlay/BoostToggler-ovl.ovl Out/switch/.overlays/BoostToggler-ovl.ovl

clean:
	@$(MAKE) -C Overlay/ clean
	@rm -r -f Out
