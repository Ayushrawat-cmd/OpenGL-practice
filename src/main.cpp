#include"config.h"
#include "triangleMesh.h"
#include "material.h"
unsigned int make_module(const std:: string &filepath, unsigned int module_type);
unsigned int make_shader(const std:: string &vertex_filepath, const std:: string & fragment_filepath);
int main() {
    // std::ifstream file;
    // std:: string line;

    // file.open("../src/shaders/vertex.txt");
    // while(std::getline(file, line)){
    //     std::cout<<line<<std::endl;
    // }
    // file.close();
    if(!glfwInit()) {
        std::cout << "Failed to initialize GLFW\n";
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required for macOS
    #endif


    GLFWwindow * window ;
    if(!glfwInit()) {
        std::cout<<"Failed to initialize GLFW\n";
        return -1;
    }
    window = glfwCreateWindow(800, 600, "Hello World", NULL, NULL);
    while(!window){
        std::cout<<"Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(GLADloadproc(glfwGetProcAddress))) {
        std::cout<<"Failed to initialize GLAD\n";
        glfwTerminate();
        return -1;
    }
    glClearColor(0.25f, 0.5f, 0.75f, 1.0f);


    unsigned int shader = make_shader(
        "../src/shaders/vertex.txt",
        "../src/shaders/fragment.txt"
    );
    TriangleMesh *triangle = new TriangleMesh();
    Material *material = new Material("../img/image.png");
    Material *mask = new Material("../img/mask.png");

    // set texture units
    glUseProgram(shader);
    glUniform1i(glGetUniformLocation(shader, "material"), 0);
    glUniform1i(glGetUniformLocation(shader, "mask"), 1);

    glm::vec3 quad_position = {-0.2f, 0.4f, 0.0f}; // little right and little down
    glm::vec3 camera_position = {-5.0f, 0.0f, 3.0f}; // viewing from little left and little above
    glm::vec3 camera_target = {0.0f, 0.0f, 0.0f};
    glm::vec3 up= {0.0f, 0.0f, 1.0f}; // up direction of the camera
    unsigned int model_loc = glGetUniformLocation(shader, "model"); // get the location of the uniform
    // mat4 model = create_matrix_transform(quad_position);
    // glUniformMatrix4fv(model_loc, 1, GL_FALSE, model.entries); // send the matrix

    

    unsigned int view_loc = glGetUniformLocation(shader, "view");
    glm::mat4 view = glm::lookAt(camera_position, camera_target, up);
    glUniformMatrix4fv(view_loc, 1, GL_FALSE, glm::value_ptr(view)); 


    glm::mat4 projection = glm::perspective(45.0f, 800.0f/600.0f, 0.1f, 10.0f); // aspect ratio is screen width/ height
    // anything less than near will be clipped and anything more than far will be clipped
    unsigned int projection_loc = glGetUniformLocation(shader, "projection");
    glUniformMatrix4fv(projection_loc, 1, GL_FALSE, glm::value_ptr(projection));

    //enable alpha blending... basically for adding transparency
    glEnable(GL_BLEND); 
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // set the blending function 10 percent of the source and 90 percent of the destination

    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        glm::mat4 model = glm::mat4(1.0f); // identity matrix
        model = glm::translate(model, quad_position); // translate the model to the desired position
        model = glm::rotate(model,  (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f)); // rotate the model around the z-axis
        glUniformMatrix4fv(model_loc, 1, GL_FALSE, glm::value_ptr(model)); // updating in every frame

        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(shader);
        material->use(0);
        mask->use(1);
        triangle->draw();
        glfwSwapBuffers(window);
    }
    glDeleteProgram(shader);
    delete triangle;
    delete material;
    delete mask;
    glfwTerminate();
    return 0;
}

unsigned int make_shader(const std:: string &vertex_filepath, const std:: string & fragment_filepath){
    std::vector<unsigned int>modules;
    modules.push_back(make_module(vertex_filepath, GL_VERTEX_SHADER)); // compile the vertex shader
    modules.push_back(make_module(fragment_filepath, GL_FRAGMENT_SHADER)); // compile the fragment shader

    unsigned int shader = glCreateProgram();
    for(unsigned int shaderModule: modules){
        glAttachShader(shader, shaderModule); // attach the shader to the program
    }
    glLinkProgram(shader); // link the program
    int success;
    glGetProgramiv(shader, GL_LINK_STATUS, &success); // check if linking was successful
    if(!success){
        char infoLog[1024];
        glGetProgramInfoLog(shader, 1024, NULL, infoLog);
        std::cout<<"ERROR::SHADER::LINKING_FAILED\n"<<infoLog<<std::endl;
    }
    for(unsigned int shaderModule: modules){
        glDeleteShader(shaderModule); // delete the shader as after linking no needed
    }

    return shader;  

}

unsigned int make_module(const std:: string &filepath, unsigned int module_type){
    std::ifstream file;
    std:: stringstream bufferedLines;
    std::string line;
    
    file.open(filepath);
    while(std::getline(file, line)){
        bufferedLines<<line<<std::endl;
    }
    std::string shaderSource =  bufferedLines.str();
    const char*shaderSourceChar = shaderSource.c_str();
    bufferedLines.str("");
    file.close();
    
    unsigned int shaderModule = glCreateShader(module_type);
    glShaderSource(shaderModule, 1, &shaderSourceChar, NULL);
    glCompileShader(shaderModule);
    int success;
    glGetShaderiv(shaderModule, GL_COMPILE_STATUS, &success); // check if compilation was successful
    if(!success){
        char infoLog[1024];
        glGetShaderInfoLog(shaderModule, 1024, NULL, infoLog);
        std::cout<<"ERROR::SHADER::COMPILATION_FAILED\n"<<infoLog<<std::endl;
    }
    return shaderModule;
}