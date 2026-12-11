! C interoperability: flat row-major buffers, explicit index arithmetic.
! This version is valid only for the bounded nonnegative demo input.
! Inputs restricted to 0..15, n <= 2048: no signed overflow.
function ese_mul_v1(n,a,b,c) bind(C,name='ese_mul_v1') result(rc)
 use iso_c_binding
 implicit none
 integer(c_size_t), value :: n
 integer(c_int32_t), intent(in) :: a(*),b(*)
 integer(c_int32_t), intent(out) :: c(*)
 integer(c_int) :: rc
 integer(c_size_t) :: i,j,k,base
 integer(c_int32_t) :: x
 rc=1
 if(n<1.or.n>2048)return
 c(1:n*n)=0
 do i=0,n-1
   do k=0,n-1
     x=a(i*n+k+1); base=k*n
     do j=1,n
       c(i*n+j)=c(i*n+j)+x*b(base+j)
     end do
   end do
 end do
 rc=0
end function
