# Run from the repository root. Only build orchestration lives here.
RSI := synthesis/rsi
RSI_CORE := $(addprefix $(RSI)/,search.metl model.metl learn.metl study.metl)
RSI_FLAGS := --io --opt
RSI_DRIVER := $(RSI_FLAGS) --files --spawn

.PHONY: rsi rsi-test rsi-bench
rsi: build/metal-rsi

build/rsi-teacher: metal $(RSI)/feature.metl $(RSI)/feature.laws.metl $(RSI_CORE)
	cat $(RSI)/feature.metl $(RSI)/feature.laws.metl >build/rsi-original.metl
	./metal check build/rsi-original.metl --order --no-solver
	cat $(RSI)/feature.metl $(RSI_CORE) >build/rsi-teacher.metl
	./metal build build/rsi-teacher.metl $(RSI_FLAGS) -o $@

build/rsi-model.kn: build/rsi-teacher
	$< >$@.tmp
	./metal check $@.tmp
	mv $@.tmp $@

build/rsi-stage: build/rsi-model.kn $(RSI)/compiler.metl metal
	cat $< $(RSI)/compiler.metl >$@.metl
	./metal build $@.metl $(RSI_DRIVER) -o $@

build/rsi-train: build/rsi-stage $(RSI_CORE) $(RSI)/feature.laws.metl
	$< feature >build/rsi-feature.metl
	cat build/rsi-feature.metl $(RSI)/feature.laws.metl >build/rsi-feature-check.metl
	./metal check build/rsi-feature-check.metl --order --no-solver
	cat build/rsi-feature.metl $(RSI_CORE) >$@.metl
	./metal build $@.metl $(RSI_FLAGS) -o $@

build/metal-rsi: build/rsi-train $(RSI)/compiler.metl metal-cross
	$< >build/rsi-retrained.kn
	cmp build/rsi-model.kn build/rsi-retrained.kn
	cat build/rsi-retrained.kn $(RSI)/compiler.metl >$@.metl
	./metal build $@.metl $(RSI_DRIVER) -o $@.tmp
	cmp build/rsi-stage $@.tmp
	mv $@.tmp $@

rsi-bench: rsi
	build/rsi-train bench >build/rsi-timing.kn
	cat build/rsi-timing.kn $(RSI)/summary.metl >build/rsi-summary.metl
	./metal build build/rsi-summary.metl --io -o build/rsi-summary
	build/rsi-summary

rsi-test: rsi
	cmp $(RSI)/evidence/learned.kn build/rsi-model.kn
	./metal-cross build build/rsi-train.metl $(RSI_FLAGS) --target aarch64 -o build/rsi-train.arm
	qemu-aarch64-static build/rsi-train.arm >build/rsi-arm.kn
	cmp build/rsi-arm.kn build/rsi-model.kn
	@set -eu; d=$$(mktemp -d build/rsi-test.XXXXXX); \
	  echo "$$d"; \
	  build/metal-rsi audit "$$d/audit" >"$$d/targets.kn"; \
	  test -f "$$d/audit/complete"; \
	  cat build/rsi-model.kn "$$d/targets.kn" tests/rsi.metl >"$$d/test.metl"; \
	  ./metal build "$$d/test.metl" --io -o "$$d/test"; "$$d/test"; \
	  build/metal-rsi compile examples/mask.kn examples/specs/mask.kn "$$d/mask"; \
	  test -f "$$d/mask/complete"; \
	  test "$$("$$d/mask/program.x86_64" 5 10 3)" = 9; \
	  if build/metal-rsi compile examples/mask.kn examples/specs/mask.kn "$$d/mask" 2>"$$d/reuse"; then exit 1; fi; \
	  grep -q 'destination must be new' "$$d/reuse"; \
	  if build/metal-rsi compile examples/mask.kn examples/specs/vote-bits.kn "$$d/bad" 2>"$$d/reject"; then exit 1; fi; \
	  grep -q 'proof or build failed' "$$d/reject"; test ! -e "$$d/bad/complete"; \
	  ./metal build tests/rsi-wrong.metl -o "$$d/wrong"; \
	  test "$$("$$d/wrong" 170 204 240)" = 172; \
	  if ./metal --json check tests/rsi-wrong.metl --spec examples/specs/mask.kn --order 2>"$$d/witness"; then exit 1; fi; \
	  grep -q '"code":"E34"' "$$d/witness"; \
	  if build/metal-rsi compile tests/rsi-wrong.metl examples/specs/mask.kn "$$d/alias" 2>"$$d/error"; then exit 1; fi; \
	  test ! -e "$$d/alias/complete"; \
	  printf '%s\n' 'list recipes { 0 }' 'list dictionary { 0 }' 'list certificate { 0 }' >"$$d/truncated.metl"; \
	  cat $(RSI)/compiler.metl >>"$$d/truncated.metl"; \
	  ./metal build "$$d/truncated.metl" $(RSI_DRIVER) -o "$$d/truncated"; \
	  if "$$d/truncated" feature >"$$d/broken" 2>"$$d/fault"; then exit 1; fi; \
	  test ! -s "$$d/broken"; grep -q 'range or overflow' "$$d/fault"; \
	  cp "$$d/targets.kn" build/rsi-targets.kn

FOUR := $(RSI)/four
FOUR_HEAD := $(FOUR)/fields.metl $(FOUR)/args.metl
FOUR_CORE := $(addprefix $(FOUR)/,checkpoint.fields.metl policy.fields.metl timing.metl catalog.metl policy.metl checkpoint.metl)
FOUR_SWEEP := $(FOUR_HEAD) $(FOUR)/neighbors.fields.metl $(FOUR_CORE) $(FOUR)/sweep.metl
FOUR_FIT := $(FOUR_HEAD) $(FOUR)/fit.fields.metl $(FOUR)/distill.fields.metl $(FOUR_CORE) $(FOUR)/distill.metl

.PHONY: rsi-four rsi-four-test rsi-four-bench
rsi-four: rsi build/rsi-four.pack build/rsi-four-run build/rsi-four-fit build/rsi-four-neighbors

build/rsi-four-book: $(addprefix $(FOUR)/,fields.metl book.fields.metl catalog.metl book.metl) metal
	cat $(filter %.metl,$^) >$@.metl
	./metal build $@.metl $(RSI_FLAGS) -o $@

build/rsi-four-check: $(FOUR)/check.metl metal
	./metal build $< --io -o $@

build/rsi-four.bin: build/rsi-four-book
	$< >$@.tmp
	mv $@.tmp $@

build/rsi-four.pack: build/rsi-four.bin build/rsi-four-check
	build/rsi-four-check pack <$< >$@.tmp
	mv $@.tmp $@

build/rsi-four-run: $(FOUR_SWEEP) $(FOUR)/run.metl metal
	cat $(filter %.metl,$^) >$@.metl
	./metal build $@.metl $(RSI_FLAGS) -o $@

build/rsi-four-fit: $(FOUR_FIT) $(FOUR)/fit.metl metal
	cat $(filter %.metl,$^) >$@.metl
	./metal build $@.metl $(RSI_FLAGS) -o $@

build/rsi-four-neighbors: $(FOUR_SWEEP) $(FOUR)/neighbors.metl metal
	cat $(filter %.metl,$^) >$@.metl
	./metal build $@.metl $(RSI_FLAGS) -o $@

build/rsi-four-distilled.kn: build/rsi-four-fit $(FOUR)/evidence/stable.txt $(FOUR)/evidence/distilled.kn
	$< distill <$(FOUR)/evidence/stable.txt >$@.tmp
	cmp $(FOUR)/evidence/distilled.kn $@.tmp
	mv $@.tmp $@

PREDICT := $(FOUR)/predict.fields.metl $(FOUR)/ones.metl $(FOUR)/predict.metl build/rsi-policy.metl

build/rsi-four-replay: $(FOUR)/evidence/panel.kn build/rsi-four-distilled.kn $(FOUR)/evidence/expected.kn $(FOUR)/replay.fields.metl $(PREDICT) $(FOUR)/replay.metl metal
	cat $(filter %.kn %.metl,$^) >$@.metl
	./metal build $@.metl $(RSI_FLAGS) -o $@

rsi-four-bench: build/rsi-four-replay
	$< >build/rsi-four-replay.kn
	./metal check build/rsi-four-replay.kn
	cat build/rsi-four-replay.kn

rsi-four-test: rsi-four rsi-test rsi-policy-test build/rsi-four-distilled.kn
	@set -eu; d=$$(mktemp -d build/rsi-four.XXXXXX); \
	  echo "$$d"; \
	  build/rsi-four-check <build/rsi-four.bin; \
	  head -c 128 build/rsi-four.bin >"$$d/truncated"; \
	  if build/rsi-four-check pack <"$$d/truncated" >"$$d/pack" 2>"$$d/error"; then exit 1; fi; \
	  grep -q 'short book' "$$d/error"; test ! -s "$$d/pack"; \
	  cat build/rsi-four.bin "$$d/truncated" >"$$d/oversize"; \
	  if build/rsi-four-check pack <"$$d/oversize" >"$$d/pack" 2>"$$d/error"; then exit 1; fi; \
	  grep -q 'trailing book data' "$$d/error"; test ! -s "$$d/pack"; \
	  cp build/rsi-four.bin "$$d/corrupt"; \
	  printf '\001' | dd of="$$d/corrupt" conv=notrunc status=none; \
	  if build/rsi-four-check pack <"$$d/corrupt" >"$$d/pack" 2>"$$d/error"; then exit 1; fi; \
	  grep -q 'invalid leaf' "$$d/error"; test ! -s "$$d/pack"; \
	  build/metal-rsi audit4 "$$d/audit" >"$$d/panel.kn"; \
	  test -f "$$d/audit/complete"; ./metal check "$$d/panel.kn"; \
	  sed '/^table builds/,$$d' "$$d/panel.kn" >"$$d/results"; \
	  sed '/^table builds/,$$d' $(FOUR)/evidence/panel.kn | cmp - "$$d/results"; \
	  build/metal-rsi compile4 $(FOUR)/example.metl $(FOUR)/example.spec.metl "$$d/example"; \
	  test -f "$$d/example/complete"; \
	  test "$$("$$d/example/program.x86_64" 1 2 3 4)" = -8; \
	  build/rsi-four-run 60 2601216 118 >"$$d/start"; \
	  build/rsi-four-run 60 0 107 <"$$d/start" >"$$d/resume"; \
	  build/rsi-four-run 60 2601216 225 raw >"$$d/control"; \
	  build/rsi-four-run 60 2601216 225 uniform >"$$d/uniform"; \
	  build/rsi-four-fit status <"$$d/uniform" >"$$d/random.kn"; ./metal check "$$d/random.kn"; \
	  head -2 "$$d/start" | build/rsi-four-fit distill >"$$d/empty.kn"; ./metal check "$$d/empty.kn"; \
	  tail -1 "$$d/control" | cut -d ' ' -f2- >"$$d/expected"; \
	  tail -1 "$$d/resume" | cut -d ' ' -f2- | cmp - "$$d/expected"; \
	  build/rsi-four-fit status <"$$d/resume" >"$$d/status.kn"; ./metal check "$$d/status.kn"; \
	  build/rsi-four-neighbors <"$$d/resume" >"$$d/sweep.kn"; ./metal check "$$d/sweep.kn"; \
	  build/rsi-four-run 60 0 100 stable <$(FOUR)/evidence/stable.txt >"$$d/stop"; \
	  tail -1 $(FOUR)/evidence/stable.txt | cut -d ' ' -f2- >"$$d/expected"; \
	  tail -1 "$$d/stop" | cut -d ' ' -f2- | cmp - "$$d/expected"; \
	  build/rsi-four-neighbors verify <"$$d/stop" >"$$d/direct.kn"; \
	  grep -q '^0 42208184920 0 42208184920 ' "$$d/direct.kn"; \
	  build/rsi-four-fit score <"$$d/stop" >"$$d/scored.kn"; \
	  sed -n '/^table expected/,$$p' "$$d/scored.kn" | cmp - $(FOUR)/evidence/expected.kn; \
	  head -c 100 "$$d/resume" >"$$d/broken"; \
	  if build/rsi-four-run 60 0 1 <"$$d/broken" >"$$d/output" 2>"$$d/error"; then exit 1; fi; \
	  test ! -s "$$d/output"; \
	  sed '$$s/^\([0-9]* [0-9]*\) [0-9]* [0-9]*/\1 0 0/' "$$d/resume" >"$$d/reset"; \
	  if build/rsi-four-run 60 0 1 <"$$d/reset" >"$$d/output" 2>"$$d/error"; then exit 1; fi; \
	  grep -q 'non-monotone checkpoint' "$$d/error"; test ! -s "$$d/output"; \
	  cp "$$d/panel.kn" build/rsi-four-panel.kn

# On an existing run, set FOUR_CONTROL_DIR and FOUR_SHORT_DIR to reuse
# the complete checkpoint logs. Otherwise create a fresh matched study.
.PHONY: rsi-four-controls
rsi-four-controls: rsi-four
	@set -eu; d=$$(mktemp -d build/rsi-controls.XXXXXX); echo "$$d"; \
	  a="$(FOUR_CONTROL_DIR)"; b="$(FOUR_SHORT_DIR)"; \
	  if test -z "$$a" && test -z "$$b"; then \
	    a="$$d"; b="$$d"; \
	    for s in $$(seq 2601217 2601232); do \
	      for mode in $$(if test $$((s % 2)) -eq 1; then echo uniform bandit; else echo bandit uniform; fi); do \
	        flag=""; if test "$$mode" = uniform; then flag=uniform; fi; \
	        build/rsi-four-run 90 "$$s" 32768 $$flag >"$$a/$$s.$$mode"; \
	      done; \
	      build/rsi-four-run 60 "$$s" 1024 >"$$b/$$s.short"; \
	      build/rsi-four-neighbors <"$$b/$$s.short" >"$$b/$$s.kn"; \
	    done; \
	  fi; \
	  test -n "$$a"; test -n "$$b"; \
	  echo 'table trial { seed random_ms random_edits random_accepts random_promotions random_train random_dev learned_ms learned_edits learned_accepts learned_promotions learned_train learned_dev short_ms short_edits short_accepts short_promotions short_train short_dev last_sweep polished_train moves_left polished_dev setup_ns sweep_ns' >"$$d/trials.kn"; \
	  for s in $$(seq 2601217 2601232); do \
	    printf '%s ' "$$s" >>"$$d/trials.kn"; \
	    for log in "$$a/$$s.uniform" "$$a/$$s.bandit" "$$b/$$s.short"; do \
	      build/rsi-four-fit status <"$$log" >"$$d/status"; \
	      tail -1 "$$log" | cut -d ' ' -f1-6 | tr '\n' ' ' >>"$$d/trials.kn"; \
	    done; \
	    sed -n '2,/^}/p' "$$b/$$s.kn" | tail -2 | head -1 | cut -d ' ' -f1-3 | tr '\n' ' ' >>"$$d/trials.kn"; \
	    sed -n '/^table neighborhood_check/{n;p;}' "$$b/$$s.kn" | cut -d ' ' -f5-7 >>"$$d/trials.kn"; \
	  done; \
	  echo '}' >>"$$d/trials.kn"; \
	  cat "$$d/trials.kn" $(FOUR)/controls.metl >"$$d/report.metl"; \
	  ./metal build "$$d/report.metl" --io -o "$$d/report"; \
	  "$$d/report" >"$$d/summary.kn"; ./metal check "$$d/summary.kn"; cat "$$d/summary.kn"

build/rsi-policy.metl: build/rsi-four-distilled.kn $(RSI)/edition/emit.metl $(RSI)/edition/edges.metl metal
	cat $< $(RSI)/edition/emit.metl >build/rsi-emit.metl
	./metal build build/rsi-emit.metl $(RSI_FLAGS) -o build/rsi-emit
	build/rsi-emit >$@.short
	if grep -q "edges(" $@.short; then cat $(RSI)/edition/edges.metl $@.short >$@.tmp; else cp $@.short $@.tmp; fi
	mv $@.tmp $@

build/rsi-inference: build/rsi-four-distilled.kn $(RSI)/edition/inference.fields.metl $(PREDICT) $(FOUR)/timing.metl $(RSI)/edition/inference.metl metal
	cat $(filter %.kn %.metl,$^) >$@.metl
	./metal build $@.metl $(RSI_FLAGS) -o $@

build/edition/peak: evaluation/observe/peak.c
	mkdir -p $(@D)
	$(CC) -O2 -static -nostdlib -fno-stack-protector -fno-pie -no-pie $< -o $@

.PHONY: rsi-paired rsi-assurance rsi-specialize
rsi-specialize: build/rsi-inference
	$< >build/rsi-inference.kn
	./metal check build/rsi-inference.kn
	cat build/rsi-inference.kn

rsi-paired: build/rsi-four-run build/edition/peak
	bash $(RSI)/edition/paired.sh "$$(mktemp -d build/rsi-pairs.XXXXXXXX)"

rsi-assurance: build/rsi-four-run build/rsi-inference build/edition/peak metal-cross
	bash evaluation/assurance/run.sh

.PHONY: rsi-seeds rsi-targets
rsi-seeds: build/rsi-four-run build/rsi-four-fit
	bash $(RSI)/edition/generalize.sh "$$(mktemp -d build/rsi-seeds.XXXXXXXX)"

rsi-targets: metal-cross build/rsi-policy.metl build/edition/peak
	bash $(RSI)/edition/targets.sh

.PHONY: rsi-proof rsi-syntax
rsi-proof:
	mkdir -p build
	bash evaluation/assurance/proof.sh

rsi-syntax: build/rsi-train build/rsi-stage build/rsi-inference build/rsi-four-run
	bash evaluation/assurance/syntax.sh

.PHONY: rsi-policy-test
rsi-policy-test: build/rsi-policy.metl
	bash $(RSI)/edition/check.sh
