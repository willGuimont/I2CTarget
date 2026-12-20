#if defined(I2CTARGET_MAIN) && !defined(PIO_UNIT_TESTING)

#if (defined(CONTROLLER_EXAMPLE) + defined(TARGET_EXAMPLE)) != 1
#error "Select exactly one I2CTarget example"
#elif defined(CONTROLLER_EXAMPLE)
#include "../examples/controller/controller.ino"
#elif defined(TARGET_EXAMPLE)
#include "../examples/target/target.ino"
#endif

#endif
