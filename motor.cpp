// Motor de programación estructurada, compilado a WebAssembly sin dependencias.
// Se usan arreglos de caracteres en lugar de string para evitar bibliotecas externas.
const int MAX=100;

struct Producto {
    char codigo[32];
    char nombre[128];
    int precioCompra, precioVenta, stock;
};

struct Estado {
    Producto productos[MAX];
    int cantidad, numeroVentas;
    double totalVendido, totalGanancia;
};

Estado estado;
char entrada[512];
int rol=0, carrito[MAX];

int longitud(const char*s){
    int n=0;
    while(s[n])
        ++n;
    return n;
}

char mayus(char c){
    return c>='a'&&c<='z'?c-32:c;
}

bool igual(const char*a,const char*b,bool ignorar=false){
    while(*a&&*b){
        if((ignorar?mayus(*a):*a)!=(ignorar?mayus(*b):*b))
            return false;
        ++a;
        ++b;
    }
    return *a==*b;
}

void copiar(char*d,const char*s,int max){
    int i=0;
    for(;i<max-1&&s[i];++i)
        d[i]=s[i];
    d[i]=0;
}

int buscarPosicion(const char*c){
    for(int i=0;i<estado.cantidad;++i)
        if(igual(c,estado.productos[i].codigo,true))
            return i;
    return -1;
}

void insertar(const char*c,const char*n,int pc,int pv,int s){
    Producto &p=estado.productos[estado.cantidad++];
    copiar(p.codigo,c,32);
    copiar(p.nombre,n,128);
    p.precioCompra=pc;
    p.precioVenta=pv;
    p.stock=s;
}

extern "C" {

char* buffer(){
    return entrada;
}

char* estado_ptr(){
    return reinterpret_cast<char*>(&estado);
}

int estado_size(){
    return sizeof(estado);
}

void iniciar(){
    estado.cantidad=0;
    estado.numeroVentas=0;
    estado.totalVendido=estado.totalGanancia=0;
    insertar("P001","Velas #0",200,350,40);
    insertar("P002","Velas Chatas #1",250,400,35);
    insertar("P003","Velas Laidy #2",300,500,30);
    insertar("P004","Velas Kerito #3",350,550,25);
    insertar("P005","Velas Kero #4",400,600,30);
    insertar("P006","Velas Velon B #5",500,800,20);
    insertar("P007","Velas Velon A #6",550,900,20);
}

int login(){
    const char*c=entrada+longitud(entrada)+1;
    rol=igual(entrada,"admin")&&igual(c,"admin123")
        ?1
        :igual(entrada,"vendedor")&&igual(c,"venta123")
            ?2
            :0;
    return rol;
}

void logout(){
    rol=0;
}

int cantidad(){
    return rol?estado.cantidad:0;
}

int buscar(){
    return rol?buscarPosicion(entrada):-1;
}

const char* codigo(int i){
    return estado.productos[i].codigo;
}

const char* nombre(int i){
    return estado.productos[i].nombre;
}

int compra(int i){
    return rol==1?estado.productos[i].precioCompra:0;
}

int venta(int i){
    return estado.productos[i].precioVenta;
}

int stock(int i){
    return estado.productos[i].stock;
}

int ventas(){
    return rol?estado.numeroVentas:0;
}

double vendido(){
    return rol?estado.totalVendido:0;
}

double ganancia(){
    return rol==1?estado.totalGanancia:0;
}

int agregar(int pc,int pv,int s){
    if(rol!=1)
        return -1;
    const char*n=entrada+longitud(entrada)+1;
    if(estado.cantidad>=MAX
       ||!entrada[0]
       ||!n[0]
       ||longitud(entrada)>31
       ||longitud(n)>127
       ||igual(entrada,"0")
       ||buscarPosicion(entrada)>=0
       ||pc<0
       ||pv<=0
       ||s<0)
        return -2;
    insertar(entrada,n,pc,pv,s);
    return 1;
}

int registrarEntrada(int i,int s){
    if(!rol||i<0||i>=estado.cantidad||s<=0||s>2147483647-estado.productos[i].stock)
        return -1;
    return estado.productos[i].stock+=s;
}

void limpiarCarrito(){
    for(int i=0;i<MAX;++i)
        carrito[i]=0;
}

int agregarItem(int i,int s){
    if(!rol||i<0||i>=estado.cantidad||s<=0||s>estado.productos[i].stock-carrito[i])
        return 0;
    carrito[i]+=s;
    return 1;
}

double total(){
    double t=0;
    for(int i=0;i<estado.cantidad;++i)
        t+=double(carrito[i])*estado.productos[i].precioVenta;
    return t;
}

int registrarVenta(double pago){
    if(!rol)
        return -1;
    double t=total();
    if(t<=0||pago<t)
        return -2;
    double g=0;
    for(int i=0;i<estado.cantidad;++i){
        Producto &p=estado.productos[i];
        if(carrito[i]>p.stock)
            return -3;
        g+=double(carrito[i])*(double(p.precioVenta)-p.precioCompra);
    }
    for(int i=0;i<estado.cantidad;++i)
        estado.productos[i].stock-=carrito[i];
    estado.numeroVentas++;
    estado.totalVendido+=t;
    estado.totalGanancia+=g;
    limpiarCarrito();
    return estado.numeroVentas;
}

}
