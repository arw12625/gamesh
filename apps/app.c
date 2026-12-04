#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <gamesh/window.h>
#include <gamesh/human_input.h>

#include <stdio.h>

#include <log.h>

#include <pthread.h>


void gam_init_log();
void gam_close_log();
void log_lock_func(bool lock, void *udata);

int onKey(const GamKeyEvent *e, void *context);
int onMouseDelta(const GamMouseDeltaEvent *e, void *context);
int onMousePos(const GamMousePosEvent *e, void *context);
int onMouseButton(const GamMouseButtonEvent *e, void *context);

static void error_callback(int e, const char *d)
{log_error("Error %d: %s\n", e, d);}


int main(void) {
	gam_init_log();
	log_info("Initializing");
	
    glfwSetErrorCallback(error_callback);
    
	GamWindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    window = gam_window_create(GAM_WINDOW_GLFW, 640, 480, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }


	GamInput gamInput;
	gam_input_init(&gamInput);
	gam_input_add_window(&gamInput, window);
	gam_input_add_on_key(&gamInput, onKey, NULL);
	gam_input_add_on_mouse_delta(&gamInput, onMouseDelta, NULL);
	gam_input_add_on_mouse_pos(&gamInput, onMousePos, NULL);
	gam_input_add_on_mouse_button(&gamInput, onMouseButton, NULL);

    /* Make the window's context current */
    gam_window_make_context_current(window);
	
	//gladLoadGL();
    if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        log_error("Failed to setup glad\n");
        exit(1);
    }

	size_t i = 0;
	log_info("Entering app loop");
    /* Loop until the user closes the window */
    while (!gam_window_should_close(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);

        /* Swap front and back buffers */
        gam_window_swap_buffers(window);

        /* Poll for and process events */
        glfwPollEvents();
		gam_window_update(window);
		gam_input_update(&gamInput);
		
		if(i % 300 == 0) {
			gam_window_set_cursor_mode(window, !window->cursorEnabled);
		}
		i++;
    }

	gam_input_free(&gamInput);
	gam_window_free(window);

    glfwTerminate();
	
	
	log_info("Exiting");
	gam_close_log();
	
	return 0;
}


// Logging

static pthread_mutex_t gam_log_mutex;
static FILE *log_fp;
void gam_init_log(void) {
	if (pthread_mutex_init(&gam_log_mutex, NULL) != 0)
    {
        log_error("\n mutex init failed\n");
        exit(1);
    }
	log_set_lock(log_lock_func, &gam_log_mutex);

	log_fp = fopen("log.txt", "w+");
	log_add_fp(log_fp, 0);
}

void gam_close_log(void) {
    pthread_mutex_destroy(&gam_log_mutex);
	fclose(log_fp);
}

void log_lock_func(bool lock, void *udata) {
	if(lock) {
		pthread_mutex_lock(udata);
	} else {
		pthread_mutex_unlock(udata);
	}
}

// input logging

int onKey(const GamKeyEvent *e, void *context) {
	log_info("Key Event\tkey %d \tscan %d \taction%d \tmods%d",
			 e->key, e->scanCode, e->action, e->mods);
	return 0;
}

int onMouseDelta(const GamMouseDeltaEvent *e, void *context) {
	log_info("Mouse delta\tx %f\ty %f", e->xdelta, e->ydelta);			 
	return 0;
}
int onMousePos(const GamMousePosEvent *e, void *context) {
	log_info("Mouse pos\tx %f\ty %f", e->xpos, e->ypos);
	return 0;
}

int onMouseButton(const GamMouseButtonEvent *e, void *context) {
	log_info("Mouse button\tbutton %d\taction %d\tmods %d",
			 e->button, e->action, e->mods);
	return 0;
}
