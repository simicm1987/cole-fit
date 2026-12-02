#include <Arduino.h>
#include <Wire.h>
#include <U8x8lib.h>
#include <math.h>

// ============================================================
// USER DATA
// ============================================================
//
// Replace ONLY these three vectors with your own measured data.
// All three vectors must have the same number of elements.
//
// f : frequency
// R : measured real part [ohm]
// X : measured imaginary/reactive part [ohm]
//
// X may be negative or positive. The code automatically detects
// the sign convention and internally uses Y = -Im(Z) > 0.
//
const float f[256] = {
  3000, 3069.12726, 3139.84738, 3212.19707, 3286.21386, 3361.93618,
  3439.40333, 3518.65551, 3599.73385, 3682.68043, 3767.5383, 3854.3515,
  3943.16509, 4034.02516, 4126.97886, 4222.07445, 4319.36126, 4418.8898,
  4520.71172, 4624.87986, 4731.44828, 4840.4723, 4952.0085, 5066.11477,
  5182.85031, 5302.27573, 5424.453, 5549.44552, 5677.31818, 5808.13733,
  5941.97088, 6078.88827, 6218.96057, 6362.26047, 6508.86235, 6658.8423,
  6812.27814, 6969.24952, 7129.8379, 7294.12662, 7462.20095, 7634.14813,
  7810.05738, 7990.02, 8174.12941, 8362.48113, 8555.17294, 8752.30483,
  8953.97912, 9160.30047, 9371.37597, 9587.31516, 9808.2301, 10034.2355,
  10265.4485, 10501.9893, 10743.9806, 10991.5479, 11244.8198, 11503.9276,
  11769.006, 12040.1924, 12317.6275, 12601.4555, 12891.8235, 13188.8823,
  13492.7861, 13803.6926, 14121.763, 14447.1627, 14780.0602, 15120.6286,
  15469.0445, 15825.4887, 16190.1463, 16563.2064, 16944.8628, 17335.3135,
  17734.7611, 18143.4129, 18561.481, 18989.1825, 19426.7392, 19874.3783,
  20332.3321, 20800.8382, 21280.1399, 21770.4858, 22272.1305, 22785.3343,
  23310.3636, 23847.4908, 24396.9947, 24959.1605, 25534.28, 26122.6516,
  26724.5807, 27340.3797, 27970.3683, 28614.8732, 29274.2292, 29948.7783,
  30638.8706, 31344.8644, 32067.1259, 32806.0301, 33561.9605, 34335.3093,
  35126.4779, 35935.877, 36763.9266, 37611.0564, 38477.7062, 39364.3257,
  40271.375, 41199.325, 42148.6572, 43119.8642, 44113.4503, 45129.931,
  46169.8338, 47233.6985, 48322.0773, 49435.5349, 50574.6493, 51740.0116,
  52932.2267, 54151.9134, 55399.7045, 56676.2478, 57982.2058, 59318.2561,
  60685.0923, 62083.4237, 63513.9761, 64977.4918, 66474.7305, 68006.4692,
  69573.5029, 71176.6448, 72816.727, 74494.6006, 76211.1365, 77967.2256,
  79763.7792, 81601.7297, 83482.0311, 85405.6592, 87373.6123, 89386.9118,
  91446.6026, 93553.7537, 95709.4586, 97914.8362, 100171.031, 102479.214,
  104840.583, 107256.364, 109727.81, 112256.205, 114842.859, 117489.117,
  120196.35, 122965.965, 125799.399, 128698.121, 131663.638, 134697.487,
  137801.243, 140976.517, 144224.957, 147548.249, 150948.118, 154426.328,
  157984.684, 161625.034, 165349.266, 169159.313, 173057.153, 177044.809,
  181124.35, 185297.893, 189567.605, 193935.702, 198404.45, 202976.169,
  207653.231, 212438.064, 217333.151, 222341.033, 227464.308, 232705.637,
  238067.738, 243553.395, 249165.455, 254906.83, 260780.5, 266789.514,
  272936.99, 279226.119, 285660.165, 292242.466, 298976.44, 305865.581,
  312913.464, 320123.748, 327500.174, 335046.571, 342766.855, 350665.033,
  358745.204, 367011.562, 375468.397, 384120.097, 392971.154, 402026.161,
  411289.817, 420766.929, 430462.418, 440381.314, 450528.765, 460910.039,
  471530.522, 482395.726, 493511.291, 504882.986, 516516.712, 528418.508,
  540594.549, 553051.156, 565794.793, 578832.075, 592169.767, 605814.792,
  619774.231, 634055.329, 648665.499, 663612.322, 678903.556, 694547.138,
  710551.185, 726924.004, 743674.093, 760810.144, 778341.051, 796275.913,
  814624.037, 833394.947, 852598.384, 872244.314, 892342.935, 912904.676,
  933940.209, 955460.452, 977476.574, 1000000};


const float R[256] = {
  119.854151, 122.632562, 120.474677, 120.229616, 120.972495, 122.317574,
  121.379864, 118.392625, 121.723363, 120.104088, 120.72627, 120.067006,
  118.13793, 122.756135, 120.138691, 119.545979, 119.615021, 122.531294,
  120.629033, 122.322344, 118.645415, 120.34982, 117.817277, 117.806355,
  118.684538, 117.861981, 121.428572, 117.229695, 118.962969, 117.073237,
  117.574268, 117.41781, 118.863131, 117.892164, 117.513917, 120.064846,
  117.779619, 118.390356, 120.574677, 120.205814, 120.007107, 117.722624,
  115.815463, 116.436461, 116.254846, 116.930484, 116.917544, 118.870388,
  117.499709, 117.670781, 116.934294, 117.403586, 118.226741, 118.925707,
  114.358385, 118.606785, 116.696575, 116.414475, 115.63688, 114.728719,
  116.472837, 113.88606, 114.780342, 116.118558, 114.352445, 113.659975,
  115.214921, 116.437275, 116.438352, 114.589206, 114.700438, 116.271308,
  112.983436, 112.661203, 113.726378, 112.258584, 113.234296, 113.172997,
  114.877869, 111.647062, 111.838713, 113.545647, 113.532087, 113.01649,
  110.390329, 111.596503, 111.457227, 112.468045, 111.803827, 111.555526,
  112.461571, 112.062096, 110.785455, 110.326005, 109.723804, 108.474324,
  111.197077, 108.586789, 108.754218, 106.290038, 108.266623, 106.540089,
  106.448183, 107.278942, 106.241417, 106.545711, 105.593933, 106.849448,
  105.66056, 105.278853, 107.751362, 105.75056, 104.175093, 105.482135,
  106.755108, 102.592411, 105.94952, 104.445423, 103.618455, 105.675818,
  101.856404, 101.933306, 104.419541, 101.297493, 104.286623, 101.807173,
  102.226353, 103.411571, 103.158808, 99.6278165, 100.685837, 102.034507,
  101.021821, 101.291335, 100.535477, 100.61137, 98.6621776, 99.141209,
  98.9987189, 98.1576418, 97.5358868, 98.8802332, 97.3231751, 98.1088959,
  98.4009998, 96.4621216, 96.4683183, 95.555056, 96.3842102, 97.1012457,
  97.1266129, 98.1544972, 95.7789569, 97.0649466, 96.1501715, 94.5984223,
  93.8053559, 95.1826338, 94.7930833, 95.0536522, 95.6992582, 94.5777064,
  95.4774677, 92.7239465, 95.4969356, 95.1831401, 95.2050974, 92.8349111,
  91.5045015, 92.4135431, 94.363121, 94.1617768, 93.9075779, 92.7673259,
  90.6050626, 91.8561974, 91.8093267, 90.4209535, 91.5702807, 93.205262,
  91.328666, 90.6495048, 90.8559384, 91.1215618, 90.6241819, 90.8117724,
  92.2664963, 91.3660343, 92.2436396, 89.3424665, 90.119074, 90.3882467,
  90.0648341, 89.2676079, 89.9388877, 88.1971301, 89.1284559, 89.3122954,
  89.4070542, 88.5574142, 89.4247849, 87.9665401, 88.5720809, 90.519441,
  88.1298288, 89.4333938, 89.3599914, 89.2479397, 89.0764652, 90.1961485,
  88.2529207, 89.4017422, 87.5219366, 89.0355537, 86.9669979, 88.5174187,
  87.1292143, 88.254648, 89.0743716, 87.285901, 88.7624328, 86.3453602,
  86.4123721, 87.5940892, 86.7150873, 86.7383023, 87.8608626, 85.5891578,
  86.1408606, 87.4458977, 88.6264487, 87.7042072, 85.6235047, 86.7383855,
  85.4182977, 86.7056763, 88.0109248, 87.2117706, 88.138995, 85.0982148,
  87.053881, 87.8996982, 86.6460621, 85.5619218, 85.5563737, 85.3440901,
  87.2460154, 86.9132016, 85.9053721, 86.9428987, 86.8865326, 85.494497,
  87.822618, 84.7509545, 85.7321592, 85.367277
};


const float X[256] = {
  -4.31632887, -4.44975436, -4.50789194, -4.57828492, -4.63543879, -4.73320685,
  -4.83106834, -4.83054339, -4.86150839, -4.99867768, -5.05063022, -5.06358324,
  -5.14051617, -5.28751666, -5.26109843, -5.31209539, -5.46559048, -5.59838415,
  -5.57501922, -5.74329087, -5.71221298, -5.96381095, -5.89092986, -6.03698301,
  -6.14093765, -6.13567472, -6.29218835, -6.41960701, -6.4716393, -6.559228,
  -6.74312362, -6.72627235, -6.76544681, -6.99951051, -6.90316577, -7.20331544,
  -7.13002512, -7.40210435, -7.30964292, -7.58909264, -7.55692432, -7.62734995,
  -7.78276365, -7.87071972, -7.96557551, -8.15726943, -8.16961953, -8.08137401,
  -8.20521297, -8.42308031, -8.60104147, -8.47613553, -8.6926813, -8.96735468,
  -9.03761522, -9.14546125, -8.97433247, -9.21171505, -9.3526536, -9.25751807,
  -9.60737094, -9.69293311, -9.76081723, -9.7639479, -9.74121344, -9.84713352,
  -10.0708202, -10.0143401, -10.1533183, -10.3180149, -10.3423763, -10.3900004,
  -10.5736235, -10.8143456, -10.7591615, -10.9175495, -11.1223417, -11.1525651,
  -10.93349, -11.0485747, -11.2752744, -11.3170747, -11.2893828, -11.4139408,
  -11.8007865, -11.6699984, -11.7838211, -11.7648947, -11.6908064, -11.8934579,
  -12.2398851, -12.1112907, -12.3193975, -12.3779202, -12.1624182, -12.2202657,
  -12.6430086, -12.4637238, -12.4511684, -12.7162742, -12.8042655, -12.6952039,
  -12.6090833, -12.874223, -12.9313549, -12.8380853, -12.7338835, -13.0281531,
  -12.7420252, -12.9954079, -12.989039, -13.1632089, -13.1142346, -12.8821728,
  -12.9319881, -13.1468777, -12.9182345, -12.8000161, -12.8209191, -13.1413837,
  -12.992076, -13.2252864, -12.7578684, -13.1380606, -12.7666718, -12.9865121,
  -12.7621323, -12.6557179, -13.0217569, -12.8204882, -12.7514391, -12.6702744,
  -12.8363122, -12.8318446, -12.4334991, -12.5292851, -12.6615536, -12.7379986,
  -12.6162095, -12.2120497, -12.1319122, -12.273356, -12.3734697, -12.1287219,
  -12.3407193, -12.1967755, -12.1818411, -12.109896, -12.0698026, -12.0065513,
  -11.9221179, -11.5996754, -11.364765, -11.3171096, -11.3249943, -11.3449025,
  -11.3960937, -11.2011368, -11.1698832, -10.9870302, -10.7176718, -10.6587161,
  -10.755237, -10.5876926, -10.552542, -10.5341406, -10.3080374, -10.3796238,
  -10.0767734, -9.97759997, -10.0761914, -9.88529709, -9.59454146, -9.54958549,
  -9.51188129, -9.62860727, -9.23780872, -9.32202072, -9.15787146, -8.93647508,
  -8.94458917, -8.92027489, -8.8592657, -8.54307432, -8.73103832, -8.3664253,
  -8.34891413, -8.33739337, -8.18030858, -8.16850993, -7.96958429, -7.98179701,
  -7.89406265, -7.6008536, -7.60950852, -7.49237385, -7.50641047, -7.38397107,
  -7.31797893, -7.17638393, -7.01756018, -6.95341142, -6.878072, -6.8355615,
  -6.64553671, -6.55971932, -6.50351438, -6.57599204, -6.4008827, -6.33836444,
  -6.28929741, -6.23875514, -5.98039408, -5.9449963, -6.00564533, -5.76703787,
  -5.80987163, -5.74208505, -5.59212725, -5.53698784, -5.33723743, -5.33735663,
  -5.25666896, -5.18412011, -5.09145664, -5.05665082, -4.898238, -4.82209446,
  -4.7794107, -4.73408308, -4.61367633, -4.65078629, -4.49020806, -4.54926059,
  -4.48339986, -4.37864453, -4.29445303, -4.30067881, -4.22228893, -4.04182986,
  -4.09363095, -3.91990722, -3.86616069, -3.83864475, -3.79932861, -3.72282892,
  -3.76566827, -3.61351967, -3.57490246, -3.47967747, -3.42694534, -3.37936776,
  -3.42625153, -3.29687555, -3.20731173, -3.19781674};

// Frequency conversion to Hz:
//   1.0     -> input f is in Hz
//   1000.0  -> input f is in kHz
//   1.0e6   -> input f is in MHz
const double FREQ_TO_HZ = 1.0;


// ============================================================
// AUTOMATIC VECTOR LENGTH
// ============================================================

constexpr size_t N_F = sizeof(f) / sizeof(f[0]);
constexpr size_t N_R = sizeof(R) / sizeof(R[0]);
constexpr size_t N_X = sizeof(X) / sizeof(X[0]);

static_assert(N_F == N_R, "f and R must have the same length");
static_assert(N_F == N_X, "f and X must have the same length");

constexpr size_t N = N_F;


// ============================================================
// NUMERICAL SETTINGS
// ============================================================

const double PI_D        = 3.14159265358979323846;
const double DET_MIN     = 1.0e-12;
const double U_DEN_MIN   = 1.0e-24;
const double REL_DEN_MIN = 1.0e-12;


// ============================================================
// OLED
//
// Seeed Studio XIAO Expansion Board:
// SSD1306 128x64 OLED over the default hardware I2C bus.
// No numeric SDA/SCL pins are hard-coded here.
// ============================================================

U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);


// ============================================================
// RESULT STRUCTURES
// ============================================================

struct FitResult {
  double a;
  double b;
  double c;

  double Rinf;
  double R1;
  double alpha;

  double q;
  double C;

  // Maps the positive internal Nyquist ordinate Y
  // back to the sign convention of the input X.
  double xSign;
};


struct RelativeErrorStats {
  double meanSignedR_pct;
  double meanSignedX_pct;

  double meanAbsR_pct;
  double meanAbsX_pct;

  double rmsR_pct;
  double rmsX_pct;

  double maxAbsR_pct;
  double maxAbsX_pct;

  size_t validR;
  size_t validX;
};


// ============================================================
// MODEL
// ============================================================

void evaluateColeModel(double freqInput,
                       double freqToHz,
                       const FitResult &fit,
                       double &Rfit,
                       double &Xfit)
{
  const double omega = 2.0 * PI_D * freqInput * freqToHz;

  const double wa =
      exp(fit.alpha * log(omega));

  const double u = fit.q * wa;

  const double theta =
      0.5 * PI_D * fit.alpha;

  const double ct = cos(theta);
  const double st = sin(theta);

  const double den =
      1.0 + 2.0 * u * ct + u * u;

  Rfit =
      fit.Rinf
      + fit.R1 * (1.0 + u * ct) / den;

  const double Yfit =
      fit.R1 * u * st / den;

  Xfit = fit.xSign * Yfit;
}


// ============================================================
// COLE / CPE PARAMETER ESTIMATION
//
// Equivalent to the Octave algorithm:
//
//   1. center data
//   2. common scaling
//   3. scalar circle moments
//   4. closed-form circle coefficients
//   5. Rinf, R1, alpha
//   6. q = R1*C
//   7. C = q/R1
//
// No nonlinear optimizer is used.
// ============================================================

bool estimateColeCPE(const float *freq,
                     const float *rMeas,
                     const float *xMeas,
                     size_t n,
                     double freqToHz,
                     FitResult &fit)
{
  if (n < 3) {
    return false;
  }

  // ----------------------------------------------------------
  // Validate data and find means
  // ----------------------------------------------------------

  double R0 = 0.0;
  double Xmean = 0.0;

  for (size_t k = 0; k < n; ++k) {

    if (!(freq[k] > 0.0) ||
        !isfinite(freq[k]) ||
        !isfinite(rMeas[k]) ||
        !isfinite(xMeas[k])) {
      return false;
    }

    R0 += rMeas[k];
    Xmean += xMeas[k];
  }

  R0 /= (double)n;
  Xmean /= (double)n;

  // ----------------------------------------------------------
  // Automatically determine input-X sign convention.
  //
  // If X is mostly negative:
  //      xSign = -1
  //      Y = -X > 0
  //
  // If X is mostly positive:
  //      xSign = +1
  //      Y = X > 0
  // ----------------------------------------------------------

  fit.xSign = (Xmean < 0.0) ? -1.0 : 1.0;

  double Y0 = 0.0;

  for (size_t k = 0; k < n; ++k) {
    Y0 += fit.xSign * xMeas[k];
  }

  Y0 /= (double)n;

  // ----------------------------------------------------------
  // Common scale factor
  // ----------------------------------------------------------

  double scl = 0.0;

  for (size_t k = 0; k < n; ++k) {

    const double Yk =
        fit.xSign * xMeas[k];

    const double dR =
        fabs(rMeas[k] - R0);

    const double dY =
        fabs(Yk - Y0);

    if (dR > scl) scl = dR;
    if (dY > scl) scl = dY;
  }

  if (!(scl > 0.0) || !isfinite(scl)) {
    return false;
  }

  // ----------------------------------------------------------
  // Scalar moments
  // ----------------------------------------------------------

  double Srr = 0.0;
  double Syy = 0.0;
  double Sry = 0.0;

  double Tr = 0.0;
  double Ty = 0.0;

  double St = 0.0;

  for (size_t k = 0; k < n; ++k) {

    const double Yk =
        fit.xSign * xMeas[k];

    const double r =
        (rMeas[k] - R0) / scl;

    const double y =
        (Yk - Y0) / scl;

    const double t =
        r * r + y * y;

    Srr += r * r;
    Syy += y * y;
    Sry += r * y;

    Tr += r * t;
    Ty += y * t;

    St += t;
  }

  // ----------------------------------------------------------
  // Closed-form circle coefficients
  // ----------------------------------------------------------

  const double D =
      Srr * Syy - Sry * Sry;

  if (fabs(D) < DET_MIN || !isfinite(D)) {
    return false;
  }

  const double A =
      (-Tr * Syy + Sry * Ty) / D;

  const double B =
      ( Tr * Sry - Srr * Ty) / D;

  const double C0 =
      -St / (double)n;

  // ----------------------------------------------------------
  // Return to original R-Y coordinates:
  //
  // R^2 + Y^2 + a*R + b*Y + c = 0
  // ----------------------------------------------------------

  fit.a =
      A * scl - 2.0 * R0;

  fit.b =
      B * scl - 2.0 * Y0;

  fit.c =
      R0 * R0 + Y0 * Y0
      - A * scl * R0
      - B * scl * Y0
      + C0 * scl * scl;

  // ----------------------------------------------------------
  // Rinf, R1, alpha
  // ----------------------------------------------------------

  const double Delta =
      fit.a * fit.a - 4.0 * fit.c;

  if (!(Delta > 0.0) || !isfinite(Delta)) {
    return false;
  }

  fit.R1 =
      sqrt(Delta);

  fit.Rinf =
      (-fit.a - fit.R1) / 2.0;

  fit.alpha =
      (2.0 / PI_D) * atan2(fit.R1, fit.b);

  if (!(fit.R1 > 0.0) ||
      !(fit.Rinf > 0.0) ||
      !(fit.alpha > 0.0) ||
      !(fit.alpha <= 1.0) ||
      !isfinite(fit.R1) ||
      !isfinite(fit.Rinf) ||
      !isfinite(fit.alpha)) {
    return false;
  }

  // ----------------------------------------------------------
  // q = R1*C
  // ----------------------------------------------------------

  double qNum = 0.0;
  double qDen = 0.0;

  size_t validPoints = 0;

  for (size_t k = 0; k < n; ++k) {

    const double Yk =
        fit.xSign * xMeas[k];

    const double denU =
        (rMeas[k] - fit.Rinf) *
        (rMeas[k] - fit.Rinf)
        + Yk * Yk;

    const double d =
        fit.Rinf + fit.R1 - rMeas[k];

    const double numU =
        d * d + Yk * Yk;

    if (denU > U_DEN_MIN) {

      const double uHat =
          sqrt(numU / denU);

      const double omega =
          2.0 * PI_D * freq[k] * freqToHz;

      const double waHat =
          exp(fit.alpha * log(omega));

      qNum += waHat * uHat;
      qDen += waHat * waHat;

      ++validPoints;
    }
  }

  if (validPoints < 3 ||
      !(qDen > 0.0) ||
      !isfinite(qDen)) {
    return false;
  }

  fit.q = qNum / qDen;
  fit.C = fit.q / fit.R1;

  if (!(fit.q > 0.0) ||
      !(fit.C > 0.0) ||
      !isfinite(fit.q) ||
      !isfinite(fit.C)) {
    return false;
  }

  return true;
}


// ============================================================
// RELATIVE ERROR
//
// Pointwise definition requested:
//
//   eR[%] = 100 * (Rfit - Rmeas) / Rmeas
//   eX[%] = 100 * (Xfit - Xmeas) / Xmeas
//
// For the OLED we use mean ABSOLUTE relative error, because
// positive and negative pointwise errors should not cancel.
// ============================================================

RelativeErrorStats calculateRelativeErrors(const float *freq,
                                           const float *rMeas,
                                           const float *xMeas,
                                           size_t n,
                                           double freqToHz,
                                           const FitResult &fit)
{
  RelativeErrorStats e = {};

  double sumR = 0.0;
  double sumX = 0.0;

  double sumAbsR = 0.0;
  double sumAbsX = 0.0;

  double sumSqR = 0.0;
  double sumSqX = 0.0;

  for (size_t k = 0; k < n; ++k) {

    double Rfit;
    double Xfit;

    evaluateColeModel(
        freq[k],
        freqToHz,
        fit,
        Rfit,
        Xfit);

    if (fabs(rMeas[k]) > REL_DEN_MIN) {

      const double relR =
          100.0 * (Rfit - rMeas[k]) / rMeas[k];

      sumR += relR;
      sumAbsR += fabs(relR);
      sumSqR += relR * relR;

      if (fabs(relR) > e.maxAbsR_pct) {
        e.maxAbsR_pct = fabs(relR);
      }

      ++e.validR;
    }

    if (fabs(xMeas[k]) > REL_DEN_MIN) {

      const double relX =
          100.0 * (Xfit - xMeas[k]) / xMeas[k];

      sumX += relX;
      sumAbsX += fabs(relX);
      sumSqX += relX * relX;

      if (fabs(relX) > e.maxAbsX_pct) {
        e.maxAbsX_pct = fabs(relX);
      }

      ++e.validX;
    }
  }

  if (e.validR > 0) {

    e.meanSignedR_pct =
        sumR / (double)e.validR;

    e.meanAbsR_pct =
        sumAbsR / (double)e.validR;

    e.rmsR_pct =
        sqrt(sumSqR / (double)e.validR);
  }

  if (e.validX > 0) {

    e.meanSignedX_pct =
        sumX / (double)e.validX;

    e.meanAbsX_pct =
        sumAbsX / (double)e.validX;

    e.rmsX_pct =
        sqrt(sumSqX / (double)e.validX);
  }

  return e;
}


// ============================================================
// SERIAL OUTPUT
// ============================================================

void printResultsToSerial(const FitResult &fit,
                          const RelativeErrorStats &err)
{
  Serial.println();
  Serial.println(F("=============================================="));
  Serial.println(F("COLE / CPE ESTIMATION"));
  Serial.println(F("=============================================="));

  Serial.print(F("N       = "));
  Serial.println(N);

  Serial.print(F("Rinf    = "));
  Serial.print(fit.Rinf, 10);
  Serial.println(F(" ohm"));

  Serial.print(F("R1      = "));
  Serial.print(fit.R1, 10);
  Serial.println(F(" ohm"));

  Serial.print(F("alpha   = "));
  Serial.println(fit.alpha, 10);

  Serial.print(F("q=R1*C  = "));
  Serial.println(fit.q, 12);

  Serial.print(F("C/Q     = "));
  Serial.println(fit.C, 12);

  Serial.print(F("C/Q*1e6 = "));
  Serial.println(fit.C * 1.0e6, 8);

  Serial.println();
  Serial.println(F("RELATIVE ERROR SUMMARY"));
  Serial.println(F("e = 100*(fit-measurement)/measurement"));

  Serial.print(F("mean(eR)       = "));
  Serial.print(err.meanSignedR_pct, 6);
  Serial.println(F(" %"));

  Serial.print(F("mean(|eR|)     = "));
  Serial.print(err.meanAbsR_pct, 6);
  Serial.println(F(" %"));

  Serial.print(F("RMS(eR)        = "));
  Serial.print(err.rmsR_pct, 6);
  Serial.println(F(" %"));

  Serial.print(F("max(|eR|)      = "));
  Serial.print(err.maxAbsR_pct, 6);
  Serial.println(F(" %"));

  Serial.println();

  Serial.print(F("mean(eX)       = "));
  Serial.print(err.meanSignedX_pct, 6);
  Serial.println(F(" %"));

  Serial.print(F("mean(|eX|)     = "));
  Serial.print(err.meanAbsX_pct, 6);
  Serial.println(F(" %"));

  Serial.print(F("RMS(eX)        = "));
  Serial.print(err.rmsX_pct, 6);
  Serial.println(F(" %"));

  Serial.print(F("max(|eX|)      = "));
  Serial.print(err.maxAbsX_pct, 6);
  Serial.println(F(" %"));
}


void printPointwiseRelativeErrors(const float *freq,
                                  const float *rMeas,
                                  const float *xMeas,
                                  size_t n,
                                  double freqToHz,
                                  const FitResult &fit)
{
  Serial.println();
  Serial.println(F("POINTWISE COMPARISON"));
  Serial.println(F("i,f,Rmeas,Rfit,eR_pct,Xmeas,Xfit,eX_pct"));

  for (size_t k = 0; k < n; ++k) {

    double Rfit;
    double Xfit;

    evaluateColeModel(
        freq[k],
        freqToHz,
        fit,
        Rfit,
        Xfit);

    const bool validR =
        fabs(rMeas[k]) > REL_DEN_MIN;

    const bool validX =
        fabs(xMeas[k]) > REL_DEN_MIN;

    const double relR =
        validR
        ? 100.0 * (Rfit - rMeas[k]) / rMeas[k]
        : NAN;

    const double relX =
        validX
        ? 100.0 * (Xfit - xMeas[k]) / xMeas[k]
        : NAN;

    Serial.print(k);
    Serial.print(',');

    Serial.print(freq[k], 8);
    Serial.print(',');

    Serial.print(rMeas[k], 8);
    Serial.print(',');

    Serial.print(Rfit, 8);
    Serial.print(',');

    if (validR) {
      Serial.print(relR, 6);
    } else {
      Serial.print(F("nan"));
    }

    Serial.print(',');

    Serial.print(xMeas[k], 8);
    Serial.print(',');

    Serial.print(Xfit, 8);
    Serial.print(',');

    if (validX) {
      Serial.println(relX, 6);
    } else {
      Serial.println(F("nan"));
    }
  }
}


// ============================================================
// OLED OUTPUT
//
// 128x64 in U8x8 text mode = 16 columns x 8 rows.
//
// eR and eX shown below are:
// mean absolute relative errors, in percent.
// ============================================================

void showResultsOnOLED(const FitResult &fit,
                       const RelativeErrorStats &err,
                       uint32_t execTimeUs)
{
  oled.clearDisplay();
  oled.setFont(u8x8_font_chroma48medium8_r);

  oled.setCursor(0, 0);
  oled.print(F("Cole/CPE N="));
  oled.print(N);

  oled.setCursor(0, 1);
  oled.print(F("Rinf="));
  oled.print(fit.Rinf, 3);

  oled.setCursor(0, 2);
  oled.print(F("R1="));
  oled.print(fit.R1, 3);

  oled.setCursor(0, 3);
  oled.print(F("a="));
  oled.print(fit.alpha, 5);

  oled.setCursor(0, 4);
  oled.print(F("C*1e6="));
  oled.print(fit.C * 1.0e6, 4);

  oled.setCursor(0, 5);
  oled.print(F("|eR|="));
  oled.print(err.meanAbsR_pct, 2);
  oled.print(F("%"));

  oled.setCursor(0, 6);
  oled.print(F("|eX|="));
  oled.print(err.meanAbsX_pct, 2);
  oled.print(F("%"));

  oled.setCursor(0, 7);
  oled.print(F("Exe="));
  oled.print(execTimeUs / 1000.0, 3);
  oled.print(F(" ms"));
}


void showFailureOnOLED()
{
  oled.clearDisplay();
  oled.setFont(u8x8_font_chroma48medium8_r);

  oled.setCursor(0, 1);
  oled.print(F("COLE/CPE"));

  oled.setCursor(0, 3);
  oled.print(F("FIT FAILED"));

  oled.setCursor(0, 5);
  oled.print(F("Check vectors"));
}


// ============================================================
// SETUP
// ============================================================

void setup()
{
  Serial.begin(115200);

  // Do not wait forever for Serial Monitor.
  delay(1000);

  Wire.begin();

  oled.begin();
  oled.setFlipMode(1);
  oled.setFont(u8x8_font_chroma48medium8_r);

  oled.clearDisplay();
  oled.setCursor(0, 2);
  oled.print(F("Cole/CPE fit"));
  oled.setCursor(0, 4);
  oled.print(F("Calculating..."));

  FitResult fit;

  // Measure only numerical processing time:
  // parameter estimation + relative-error calculation.
  const uint32_t execStartUs = micros();

  const bool ok =
      estimateColeCPE(
          f,
          R,
          X,
          N,
          FREQ_TO_HZ,
          fit);

  if (!ok) {

    Serial.println();
    Serial.println(F("ERROR: Cole/CPE estimation failed."));
    Serial.println(F("Check data, frequency units and physical validity."));

    showFailureOnOLED();
    return;
  }

  const RelativeErrorStats err =
      calculateRelativeErrors(
          f,
          R,
          X,
          N,
          FREQ_TO_HZ,
          fit);

  const uint32_t execTimeUs = micros() - execStartUs;

  printResultsToSerial(fit, err);

  printPointwiseRelativeErrors(
      f,
      R,
      X,
      N,
      FREQ_TO_HZ,
      fit);

  showResultsOnOLED(fit, err, execTimeUs);
}


// ============================================================
// LOOP
//
// Nothing is recalculated continuously.
// The fit is performed once after reset/power-up.
// ============================================================

void loop()
{
}
