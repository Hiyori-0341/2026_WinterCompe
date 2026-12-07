#pragma once

/// <summary>
/// イージング関数を提供する名前空間
/// 引数のtは0から1の範囲で変化し、戻り値も0から1の範囲で変化する。
/// このとき、渡す値は移動する値ではなく、時間の経過を表す値である。
/// </summary>
namespace Easing
{
    /// <summary>
	/// 引数tを0から1の範囲に制限する関数
	/// tが0未満の場合は0を返し、tが1を超える場合は1を返す。
    /// </summary>
    /// <returns></returns>
    constexpr float Clamp01(float t)
    {
        return t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    }

    /// <summary>
    /// 経過時間を主要時間で割り、0~1の時間進行率を求める
    /// </summary>
    /// <param name="elapsed">経過時間。durationと同じ時間単位で指定する</param>
    /// <param name="duration">開始から終了までの所要時間</param>
    /// <returns>
    /// 0~1に制限した時間進行率
    /// durationが0以下の場合は完了を表す1を返す
    /// </returns>
    constexpr float Progress(float elapsed, float duration)
    {
        return duration <= 0.0f ? 1.0f : Clamp01(elapsed / duration);
    }

    /// <summary>
    /// 時間進行率をそのまま返す。
    /// 一定速度の補完に使用する
    /// </summary>
    /// <param name="t">
    /// 時間進行率
    /// 0が開始、１が終了
    /// </param>
    /// <returns>
    /// 入力と同じ進行率
    /// </returns>
    constexpr float Linear(float t)
    {
        return Clamp01(t);
    }

    /// <summary>
	/// 二乗した値で変化するイージング関数
    /// ゆっくり始まって徐々に加速する進行率を求める
    /// </summary>
    /// <param name="t">
    /// o~1の時間進行率
    /// </param>
    /// <returns>
    /// 0~1の補間用進行率
    /// </returns>
    constexpr float InQuad(float t)
    {
        t = Clamp01(t);
        return t * t;
    }

    /// <summary>
    /// 1 - ( 1 - t )の2乗で早く始まって徐々に減速する進行率を求める
    /// </summary>
    /// <param name="t">
    /// 0~1の時間進行率
    /// </param>
    /// <returns>
    /// 0~1の補間用進行率
    /// </returns>
    constexpr float OutQuad(float t)
    {
        t = Clamp01(t);
        return t * (2.0f - t);
    }

    /// <summary>
    /// 前半で加速し、後半で減速する進行率を2次式で求める
    /// 時間進行率0.5のとき、補間用進行率も0.5になる
    /// </summary>
    /// <param name="t">
    /// 0~1の時間進行率
    /// </param>
    /// <returns>
    /// 0~1の補間用進行率
    /// </returns>
    constexpr float InOutQuad(float t)
    {
        t = Clamp01(t);
        const float u = 1.0f - t;
        return t < 0.5f ? 2.0f * t * t : 1.0f - 2.0f * u * u;
    }

    /// <summary>
    /// 時間進行率を3乗し、ゆっくり始まって徐々に加速する進行率を求める
    /// InQuadより開始付近の進みが遅く、後半の加速が強い
    /// </summary>
    /// <param name="t">
    /// 0~1の時間進行率
    /// </param>
    /// <returns>
    /// 0~1の補間用進行率
    /// </returns>
    constexpr float InCubic(float t)
    {
        t = Clamp01(t);
        return t * t * t;
    }

    /// <summary>
    /// 早く始まり、徐々に減速して停止する進行率を3次式で求める。
    /// OutQuadより前半に大きく進み、終了付近でゆっくり動く
    /// </summary>
    /// <param name="t">
    /// 0~1の時間進行率
    /// </param>
    /// <returns>
    /// 0~1の補間用進行率
    /// </returns>
    constexpr float OutCubic(float t)
    {
        const float u = 1.0f - Clamp01(t);
        return 1.0f - u * u * u;
    }

    /// <summary>
    /// 前半で加速し、後半で減速する進行率を3次式で求める
    /// InOutQuadより、開始・終了付近の動きが遅く、中央付近の動きが速い
    /// </summary>
    /// <param name="t">
    /// 0~1の時間進行率
    /// </param>
    /// <returns>
    /// 0~1の補間用進行率
    /// </returns>
    constexpr float InOutCubic(float t)
    {
        t = Clamp01(t);
        const float u = 1.0f - t;
        return t < 0.5f ? 4.0f * t * t * t : 1.0f - 4.0f * u * u * u;
    }

    /// <summary>
    /// 始まりと終わりの速度が0になる、滑らかな進行率を求める
    /// 計算式：t * t * (3 - 2 * t)
    /// </summary>
    /// <param name="t">
    /// 0~1の時間進行率
    /// </param>
    /// <returns>
    /// 0~1の補間用進行率
    /// </returns>
    constexpr float SmoothStep(float t)
    {
        t = Clamp01(t);
        return t * t * (3.0f - 2.0f * t);
    }

    /// <summary>
    /// 終了値を一度通り越してから戻る動きの進行率を求める
    /// UIの登場や拡大などの、動きを強調する演出に使用する
    /// </summary>
    /// <param name="t">
    /// 0~1の時間進行率
    /// </param>
    /// <returns>
    /// 補間用進行率
    /// 開始時は0、終了時は1となり、途中で1を超える
    /// </returns>
    /// <remarks>
    /// 通り越す動きを保つために戻り値を0~1に制限しないこと
    /// </remarks>
    constexpr float OutBack(float t)
    {
        t = Clamp01(t);
        if (t <= 0.0f) return 0.0f;
        if (t >= 1.0f) return 1.0f;
        constexpr float c1 = 1.70158f;
        constexpr float c3 = c1 + 1.0f;
        const float u = t - 1.0f;
        return 1.0f + c3 * u * u * u + c1 * u * u;
    }

    /// <summary>
    /// 開始値と終了値の間を、指定した割合で線形補間する
    /// 計算式：start + ( end - start ) * weight
    /// </summary>
    /// <param name="start">補間の開始値</param>
    /// <param name="end">補間の終了値</param>
    /// <param name="weight">補間の割合イージング関数の戻り値を指定できる</param>
    /// <returns>
    /// weightが0なら開始値、1なら終了値
    /// 0~1の範囲外では、開始値と終了値の区間外の値を返す
    /// </returns>
    constexpr float Lerp(float start, float end, float weight)
    {
        if (weight == 0.0f) return start;
        if (weight == 1.0f) return end;
        return start + (end - start) * weight;
    }

    using Curve = float (*)(float);

    /// <summary>
    /// 経過時間に応じて、開始値から終了値までを指定したイージングで補間する。
    /// 時間進行率の計算、イージングの適用、値の補間をまとめて行う。
    /// </summary>
    /// <param name="start">補間の開始値。</param>
    /// <param name="end">補間の終了値。</param>
    /// <param name="elapsed">経過時間。durationと同じ時間単位で指定する。</param>
    /// <param name="duration">開始から終了までの所要時間。0以下の場合は即座に完了する。</param>
    /// <param name="curve">
    /// 使用するイージング関数。省略時はOutCubicを使用する。
    /// nullptrの場合は一定速度で補間する。
    /// </param>
    /// <returns>
    /// 補間後の値。
    /// 経過時間が0以下なら開始値、所要時間以上なら終了値を返す。
    /// ただし、所要時間が0以下の場合は終了値を返す。
    /// OutBackなどを指定した場合、途中で開始値と終了値の区間外になることがある。
    /// </returns>
    /// <remarks>
    /// 経過時間の加算と、戻り値の座標・角度などへの反映は呼び出し側で行う。
    /// 開始値と終了値は、アニメーション開始時に保存した値を使用する。
    /// </remarks>
    inline float Tween(float start, float end, float elapsed, float duration,
        Curve curve = OutCubic)
    {
        const float t = Progress(elapsed, duration);
        if (t <= 0.0f) return start;
        if (t >= 1.0f) return end;
        return Lerp(start, end, curve ? curve(t) : t);
    }
}
