/*
  Deque Inline Implementations
  Copyright (C) 2026  YangJie <yangjie98765@yeah.net>

  This program is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License along
  with this program; if not, write to the Free Software Foundation, Inc.,
  51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
*/

#ifndef __J_I_DEQUE_H
#define __J_I_DEQUE_H

#include <stddef.h> /* ptrdiff_t */
#include <string.h>
#include <_compiler.h>

#define _I_DEQUE_ITERATOR_REND  ((uint8_t*)(uintptr_t)JDSC_ITERATOR_REND)

#ifndef is_null
#define is_null(X) (!(X))
#endif /* is_null */

typedef struct i_deque {
    const class_deque_ops_t* ops;
    deque_dtype_t    dtype;
    deque_step_t     step;
    deque_align_t    align;
    deque_size_t     bkt_size;
    uint8_t**        bkt;
    uint8_t*         swap;
    deque_bcount_t   bkt_count;
    deque_iterator_t begin;
    deque_iterator_t end;
    bool             sso;
    class_deque_ops_t ops_obj;
} i_deque_t;

HEADER_STATIC_INLINE
uint8_t* ___i_deque_ptr_add(const uint8_t* p, ptrdiff_t n, deque_step_t step)
{
    return (uint8_t*)p + (ptrdiff_t)step * n;
}

HEADER_STATIC_INLINE
uint8_t* ___i_deque_ptr_sub(const uint8_t* p, ptrdiff_t n, deque_step_t step)
{
    return ___i_deque_ptr_add(p, -n, step);
}

HEADER_STATIC_INLINE
ptrdiff_t ___i_deque_ptr_diff(const uint8_t* p1, const uint8_t* p2, deque_step_t step)
{
    return (ptrdiff_t)((p1 - p2) / (ptrdiff_t)step);
}

#define __i_deque_ptr_add(_p, _n, _step)    ___i_deque_ptr_add((_p), (ptrdiff_t)(_n), (_step))
#define __i_deque_ptr_sub(_p, _n, _step)    ___i_deque_ptr_sub((_p), (ptrdiff_t)(_n), (_step))
#define __i_deque_ptr_diff(_p1, _p2, _step) ___i_deque_ptr_diff((_p1), (_p2), (_step))

HEADER_STATIC_INLINE
void __i_deque_set_bkt(deque_iterator_t* it, uint8_t** bkt)
{
    ptrdiff_t n = it->end - it->begin;
    it->bkt   = bkt;
    it->begin = *bkt;
    it->end   = it->begin + n;
}

HEADER_STATIC_INLINE
void __i_deque_set_bkt_r(deque_r_iterator_t* rit, uint8_t** bkt)
{
    ptrdiff_t n = rit->end - rit->begin;
    rit->bkt   = bkt;
    rit->begin = *bkt;
    rit->end   = rit->begin + n;
}

HEADER_STATIC_INLINE
void __i_deque_set_bkt_n(deque_iterator_t* it, uint8_t** bkt, deque_size_t n, deque_step_t step)
{
    it->step  = step;
    it->bkt   = bkt;
    it->begin = *bkt;
    it->end   = __i_deque_ptr_add(it->begin, n, step);
}

HEADER_STATIC_INLINE
void __i_deque_set_bkt_n_r(deque_r_iterator_t* rit, uint8_t** bkt, deque_size_t n, deque_step_t step)
{
    rit->step  = step;
    rit->bkt   = bkt;
    rit->begin = *bkt;
    rit->end   = __i_deque_ptr_add(rit->begin, n, step);
}

HEADER_STATIC_INLINE
deque_iterator_t __i_deque_advance_slow(deque_iterator_t it, deque_size_t n)
{
    const ptrdiff_t off = n + __i_deque_ptr_diff(it.cur, it.begin, it.step);
    const ptrdiff_t s = __i_deque_ptr_diff(it.end, it.begin, it.step);

    if (off >= 0 && off < s) {
        it.cur = __i_deque_ptr_add(it.cur, n, it.step);
        return it;
    }

    {
        const ptrdiff_t noff = off > 0 ? off / s : -((-off - 1) / s) - 1;

        __i_deque_set_bkt(&it, it.bkt + noff);
        it.cur = __i_deque_ptr_add(it.begin, (off - noff * s), it.step);
    }
    return it;
}

HEADER_STATIC_INLINE
deque_iterator_t __i_deque_advance_fast(deque_iterator_t it, deque_size_t n)
{
    const ptrdiff_t off = n + __i_deque_ptr_diff(it.cur, it.begin, it.step);
    const ptrdiff_t s = __i_deque_ptr_diff(it.end, it.begin, it.step);

    if (off >= 0 && off < s) {
        it.cur = __i_deque_ptr_add(it.cur, n, it.step);
        return it;
    }

    {
        const int shift = __builtin_ctz((unsigned)s);
        const ptrdiff_t noff = off > 0 ? off >> shift : -((-off - 1) >> shift) - 1;

        __i_deque_set_bkt(&it, it.bkt + noff);
        it.cur = __i_deque_ptr_add(it.begin, (off - noff * s), it.step);
    }
    return it;
}

HEADER_STATIC_INLINE
deque_iterator_t __i_deque_advance(deque_iterator_t it, deque_size_t n)
{
    return __i_deque_advance_fast(it, n);
}

#if 1
HEADER_STATIC_INLINE
deque_size_t __i_deque_iterator_distance(deque_iterator_t begin, deque_iterator_t end)
{
    if (begin.bkt == end.bkt)
        return (deque_size_t)__i_deque_ptr_diff(end.cur, begin.cur, begin.step);
    return (deque_size_t)(
            __i_deque_ptr_diff(begin.end, begin.begin, begin.step) * (end.bkt - begin.bkt - 1)
            + __i_deque_ptr_diff(end.cur, end.begin, begin.step)
            + __i_deque_ptr_diff(begin.end, begin.cur, begin.step));
}
#else
HEADER_STATIC_INLINE
deque_size_t __i_deque_iterator_distance(deque_iterator_t begin, deque_iterator_t end)
{
    if (begin.bkt == end.bkt)
        return (deque_size_t)__i_deque_ptr_diff(end.cur, begin.cur, begin.step);
    return (deque_size_t)(
            ((size_t)(begin.end - begin.cur)
             + (size_t)(end.bkt - begin.bkt - 1) * (size_t)(begin.end - begin.begin)
             + (size_t)(end.cur - end.begin)) / begin.step);
}
#endif

HEADER_STATIC_INLINE
bool i_deque_is_null_iterator(deque_iterator_t it)
{
    return is_null(it.cur);
}

HEADER_STATIC_INLINE
deque_iterator_t i_deque_null_iterator(void)
{
    deque_iterator_t it;
    it.cur = NULL;
    return it;
}

HEADER_STATIC_INLINE
deque_r_iterator_t i_deque_null_r_iterator(void)
{
    deque_r_iterator_t rit;
    rit.cur = NULL;
    return rit;
}





HEADER_STATIC_INLINE
deque_size_t __i_deque_size(const i_deque_t* _this)
{
    return __i_deque_iterator_distance(_this->begin, _this->end);
}

HEADER_STATIC_INLINE
deque_size_t i_deque_size(const i_deque_t* _this)
{
    return is_null(_this) ? -1 : __i_deque_size(_this);
}

HEADER_STATIC_INLINE
bool __i_deque_empty(const i_deque_t* _this)
{
    return _this->end.cur == _this->begin.cur;
}

HEADER_STATIC_INLINE
deque_iterator_t __i_deque_end(const i_deque_t* _this)
{
    return _this->end;
}

HEADER_STATIC_INLINE
deque_iterator_t i_deque_end(const i_deque_t* _this)
{
    JDSC_ASSERT(!is_null(_this));
#if JDSC_ITERATOR_ERR_NULL
    if (is_null(_this))
        return i_deque_null_iterator();
#endif /* JDSC_ITERATOR_ERR_NULL */
    return __i_deque_end(_this);
}

HEADER_STATIC_INLINE
deque_iterator_t __i_deque_begin(const i_deque_t* _this)
{
    return _this->begin;
}

HEADER_STATIC_INLINE
deque_iterator_t i_deque_begin(const i_deque_t* _this)
{
    JDSC_ASSERT(!is_null(_this));
#if JDSC_ITERATOR_ERR_NULL
    if (is_null(_this))
        return i_deque_null_iterator();
#endif /* JDSC_ITERATOR_ERR_NULL */
    return __i_deque_begin(_this);
}

HEADER_STATIC_INLINE
deque_iterator_t __i_deque_next(deque_iterator_t it)
{
    JDSC_ASSERT(!is_null(it.cur) && !is_null(it.begin)
                && !is_null(it.end) && !is_null(it.bkt));

#if JDSC_ITERATOR_ERR_NULL
    if (is_null(it.cur) || is_null(it.begin)
        || is_null(it.end) || is_null(it.bkt))
        return i_deque_null_iterator();
#endif /* JDSC_ITERATOR_ERR_NULL */

    it.cur = __i_deque_ptr_add(it.cur, 1, it.step);
    if (it.cur == it.end) {
        __i_deque_set_bkt(&it, it.bkt + 1);
        it.cur = it.begin;
    }
    return it;
}

HEADER_STATIC_INLINE
deque_iterator_t i_deque_next(deque_iterator_t it)
{
    return __i_deque_next(it);
}

HEADER_STATIC_INLINE
deque_iterator_t __i_deque_prev(deque_iterator_t it)
{
    JDSC_ASSERT(!is_null(it.cur) && !is_null(it.begin)
                && !is_null(it.end) && !is_null(it.bkt));

#if JDSC_ITERATOR_ERR_NULL
    if (is_null(it.cur) || is_null(it.begin)
        || is_null(it.end) || is_null(it.bkt))
        return i_deque_null_iterator();
#endif /* JDSC_ITERATOR_ERR_NULL */

    if (it.cur == it.begin) {
        __i_deque_set_bkt(&it, it.bkt - 1);
        it.cur = it.end;
    }
    it.cur = __i_deque_ptr_sub(it.cur, 1, it.step);
    return it;
}

HEADER_STATIC_INLINE
deque_iterator_t i_deque_prev(deque_iterator_t it)
{
    return __i_deque_prev(it);
}

HEADER_STATIC_INLINE
deque_r_iterator_t __i_deque_rend(const i_deque_t* _this)
{
    deque_r_iterator_t rit;

    rit.cur       = _I_DEQUE_ITERATOR_REND;
    rit.begin     = _this->begin.begin;
    rit.end       = _this->begin.end;
    rit.bkt       = _this->begin.bkt;
    rit.begin_cur = _this->begin.cur;
    rit.step      = _this->step;
    return rit;
}

HEADER_STATIC_INLINE
deque_r_iterator_t i_deque_rend(const i_deque_t* _this)
{
    JDSC_ASSERT(!is_null(_this));
#if JDSC_ITERATOR_ERR_NULL
    if (is_null(_this))
        return i_deque_null_r_iterator();
#endif /* JDSC_ITERATOR_ERR_NULL */
    return __i_deque_rend(_this);
}

HEADER_STATIC_INLINE
deque_r_iterator_t __i_deque_rbegin(const i_deque_t* _this)
{
    deque_r_iterator_t rit;
    deque_iterator_t   it;

    if (__i_deque_empty(_this))
        return __i_deque_rend(_this);

    it = __i_deque_prev(_this->end);
    rit.cur       = it.cur;
    rit.begin     = it.begin;
    rit.end       = it.end;
    rit.bkt       = it.bkt;
    rit.begin_cur = _this->begin.cur;
    rit.step      = _this->step;
    return rit;
}

HEADER_STATIC_INLINE
deque_r_iterator_t i_deque_rbegin(const i_deque_t* _this)
{
    JDSC_ASSERT(!is_null(_this));
#if JDSC_ITERATOR_ERR_NULL
    if (is_null(_this))
        return i_deque_null_r_iterator();
#endif /* JDSC_ITERATOR_ERR_NULL */
    return __i_deque_rbegin(_this);
}

HEADER_STATIC_INLINE
deque_r_iterator_t __i_deque_rnext(deque_r_iterator_t rit)
{
    JDSC_ASSERT(!is_null(rit.cur) && !is_null(rit.begin)
                && !is_null(rit.end) && !is_null(rit.bkt)
                && !is_null(rit.begin_cur)
                && _I_DEQUE_ITERATOR_REND != rit.cur);

#if JDSC_ITERATOR_ERR_NULL
    if (is_null(rit.cur) || is_null(rit.begin)
        || is_null(rit.end) || is_null(rit.bkt)
        || is_null(rit.begin_cur)
        || _I_DEQUE_ITERATOR_REND == rit.cur)
        return i_deque_null_r_iterator();
#endif /* JDSC_ITERATOR_ERR_NULL */

    if (rit.cur == rit.begin_cur) {
        rit.cur = _I_DEQUE_ITERATOR_REND;
        return rit;
    }

    if (rit.cur == rit.begin) {
        __i_deque_set_bkt_r(&rit, rit.bkt - 1);
        rit.cur = rit.end;
    }
    rit.cur = __i_deque_ptr_sub(rit.cur, 1, rit.step);
    return rit;
}

HEADER_STATIC_INLINE
deque_r_iterator_t i_deque_rnext(deque_r_iterator_t rit)
{
    return __i_deque_rnext(rit);
}

HEADER_STATIC_INLINE
deque_r_iterator_t __i_deque_rprev(deque_r_iterator_t rit)
{
    JDSC_ASSERT(!is_null(rit.cur) && !is_null(rit.begin)
                && !is_null(rit.end) && !is_null(rit.bkt)
                && !is_null(rit.begin_cur));

#if JDSC_ITERATOR_ERR_NULL
    if (is_null(rit.cur) || is_null(rit.begin)
        || is_null(rit.end) || is_null(rit.bkt)
        || is_null(rit.begin_cur))
        return i_deque_null_r_iterator();
#endif /* JDSC_ITERATOR_ERR_NULL */

    if (rit.cur == _I_DEQUE_ITERATOR_REND) {
        rit.cur = rit.begin_cur;
        return rit;
    }

    rit.cur = __i_deque_ptr_add(rit.cur, 1, rit.step);
    if (rit.cur == rit.end) {
        __i_deque_set_bkt_r(&rit, rit.bkt + 1);
        rit.cur = rit.begin;
    }
    return rit;
}

HEADER_STATIC_INLINE
deque_r_iterator_t i_deque_rprev(deque_r_iterator_t rit)
{
    return __i_deque_rprev(rit);
}





HEADER_STATIC_INLINE /* JDSC_LOGIC_FRAGMENT */ /* Because of performance */
deque_iterator_t __i_deque_iterator(const i_deque_t* _this, deque_index_t index)
{
    return __i_deque_advance(_this->begin, index);
}

HEADER_STATIC_INLINE
deque_iterator_t i_deque_iterator(const i_deque_t* _this, deque_index_t index)
{
    if (!is_null(_this) && index < __i_deque_size(_this))
        return __i_deque_iterator(_this, index);
    return i_deque_null_iterator();
}

HEADER_STATIC_INLINE /* JDSC_LOGIC_FRAGMENT */ /* Because of performance */
deque_value_t __i_deque_at(const i_deque_t* _this, deque_index_t index)
{
    return (deque_value_t){ .u8 = __i_deque_advance(_this->begin, index).cur, };
}

HEADER_STATIC_INLINE
deque_value_t i_deque_at(const i_deque_t* _this, deque_index_t index)
{
    if (!is_null(_this) && index < __i_deque_size(_this))
        return __i_deque_at(_this, index);
    return (deque_value_t){ .u8 = NULL, };
}

HEADER_STATIC_INLINE
deque_value_t __i_deque_back(const i_deque_t* _this)
{
    JDSC_ASSERT(!__i_deque_empty(_this));
    return (deque_value_t){ .u8 = __i_deque_prev(__i_deque_end(_this)).cur, };
}

HEADER_STATIC_INLINE
deque_value_t i_deque_back(const i_deque_t* _this)
{
    if (!is_null(_this))
        return __i_deque_back(_this);
    return (deque_value_t){ .u8 = NULL, };
}

HEADER_STATIC_INLINE
deque_value_t __i_deque_front(const i_deque_t* _this)
{
    JDSC_ASSERT(!__i_deque_empty(_this));
    return (deque_value_t){ .u8 = __i_deque_begin(_this).cur, };
}

HEADER_STATIC_INLINE
deque_value_t i_deque_front(const i_deque_t* _this)
{
    if (!is_null(_this))
        return __i_deque_front(_this);
    return (deque_value_t){ .u8 = NULL, };
}





HEADER_STATIC_INLINE
bool __i_deque_slot_write(const i_deque_t* _this, void* slot, deque_data_t data)
{
    if (!is_null(_this->ops) && !is_null(_this->ops->copy_data)) {
        deque_data_t tdata = data;
        ds_sso_t view;

        if (_this->sso) {
            __ds_ops_sso_constructor(&view, (const char*)data); /* Never return false */
            tdata = (deque_data_t)&view;
        }

        return _this->ops->copy_data(tdata, (deque_data_t*)slot);
    }

    switch (_this->step)
    {
    case 1: *(uint8_t*)slot  = (uint8_t)data;  break;
    case 2: *(uint16_t*)slot = (uint16_t)data; break;
    case 4: *(uint32_t*)slot = (uint32_t)data; break;
    case 8: __ds_token_store_8(slot, data); break;
    default: return false;
    }
    return true;
}

HEADER_STATIC_INLINE
deque_data_t __i_deque_slot_read(const i_deque_t* _this, const void* slot)
{
    const deque_dtype_t dtype = _this->dtype;

    if (dtype & SEQ_CNTR_DTYPE_MASK_TOKEN_ADDR) {
        return (deque_data_t)(uintptr_t)slot;
    } else if (dtype & SEQ_CNTR_DTYPE_MASK_SINT) {
        switch (_this->step)
        {
        case 1: return (int8_t)*(const int8_t*)slot;
        case 2: return (int16_t)*(const int16_t*)slot;
        case 4: return (int32_t)*(const int32_t*)slot;
        case 8: return __ds_token_load_8(slot);
        default: return (deque_data_t)(uintptr_t)slot;
        }
    } else if (dtype & (SEQ_CNTR_DTYPE_MASK_UINT | SEQ_CNTR_DTYPE_MASK_FLOAT)) {
        switch (_this->step)
        {
        case 1: return (uint8_t)*(const uint8_t*)slot;
        case 2: return (uint16_t)*(const uint16_t*)slot;
        case 4: return (uint32_t)*(const uint32_t*)slot;
        case 8: return __ds_token_load_8(slot);
        default: return (deque_data_t)(uintptr_t)slot;
        }
    } else {
        return (deque_data_t)(uintptr_t)slot;
    }
}

HEADER_STATIC_INLINE
bool __i_deque_slot_equal(deque_step_t step, deque_data_t data, const void* slot)
{
    switch (step) {
    case 1: return (uint8_t)data  == *(const uint8_t*)slot;
    case 2: return (uint16_t)data == *(const uint16_t*)slot;
    case 4: return (uint32_t)data == *(const uint32_t*)slot;
    case 8: return __ds_token_equal_8(data, slot);
    default: return false;
    }
}

HEADER_STATIC_INLINE
void __i_deque_slot_memmove(const i_deque_t* _this, uint8_t* dest, const uint8_t* src)
{
    if (dest != src) {
        switch (_this->step) {
        case 1:  memmove(dest, src, 1);  return ;
        case 2:  memmove(dest, src, 2);  return ;
        case 4:  memmove(dest, src, 4);  return ;
        case 8:  memmove(dest, src, 8);  return ;
        case 16: memmove(dest, src, 16); return ;
        case 24: memmove(dest, src, 24);
#ifdef JDSC_32BIT
                if (_this->sso) __ds_ops_fix_sso((deque_data_t)dest);
#endif /* JDSC_32BIT */
            return ;
        case 32: memmove(dest, src, 32);
#ifdef JDSC_64BIT
                if (_this->sso) __ds_ops_fix_sso((deque_data_t)dest);
#endif /* JDSC_64BIT */
            return ;
        default: memmove(dest, src, _this->step); return ;
        }
    }
}

HEADER_STATIC_INLINE
void __i_deque_slot_move(const i_deque_t* _this, uint8_t* dest, const uint8_t* src)
{
    if (is_null(_this->ops) || is_null(_this->ops->__move))
        __i_deque_slot_memmove(_this, dest, src);
    else if (dest != src)
        _this->ops->__move((deque_data_t)dest, (deque_data_t)src);
}

HEADER_STATIC_INLINE /* JDSC_LOGIC_FRAGMENT */ /* Because of `slot` */
bool __i_deque_replace(i_deque_t* _this, uint8_t* slot, deque_data_t data)
{
    if (!is_null(_this->ops) && !is_null(_this->ops->valid_data) && !_this->ops->valid_data(data))
        return false;

    if (_this->sso) {
        if (data == __ds_ops_char_addr_sso((deque_data_t)slot))
            return true;
    } else if ((_this->dtype & SEQ_CNTR_DTYPE_MASK_TOKEN_ADDR) && data == (deque_data_t)slot) {
        return true;
    } else if (!is_null(_this->ops) && is_null(_this->ops->copy_data)
               && !is_null(_this->ops->free_data) && data == __i_deque_slot_read(_this, slot)) {
        return true;
    }

    if (is_null(_this->ops) || is_null(_this->ops->copy_data)) {
        if (!is_null(_this->ops) && !is_null(_this->ops->free_data))
            _this->ops->free_data((deque_data_t*)slot);

        __i_deque_slot_write(_this, slot, data);
        return true;
    }

    if (!__i_deque_slot_write(_this, _this->swap, data))
        return false;

    if (!is_null(_this->ops) && !is_null(_this->ops->free_data))
        _this->ops->free_data((deque_data_t*)slot);

    __i_deque_slot_move(_this, slot, _this->swap);

    return true;
}

HEADER_STATIC_INLINE
bool __i_deque_iterator_in_range(const i_deque_t* _this, deque_iterator_t it)
{
    uintptr_t bb, eb, ib, bc, ec, ic;

    bb = (uintptr_t)_this->begin.bkt;
    eb = (uintptr_t)_this->end.bkt;
    ib = (uintptr_t)it.bkt;

    if (ib < bb || ib > eb)
        return false;

    ic = (uintptr_t)it.cur;

    if (ib == bb) {
        bc = (uintptr_t)_this->begin.cur;
        if (ic < bc)
            return false;
    }

    if (ib == eb) {
        ec = (uintptr_t)_this->end.cur;
        if (ic >= ec)
            return false;
    }

    return true;
}

HEADER_STATIC_INLINE /* JDSC_LOGIC_FRAGMENT */ /* Because of performance */
bool __i_deque_replace_it(i_deque_t* _this, deque_iterator_t pos, deque_data_t data)
{
    return __i_deque_replace(_this, pos.cur, data);
}

HEADER_STATIC_INLINE
bool i_deque_replace_it(i_deque_t* _this, deque_iterator_t pos, deque_data_t data)
{
    if (!is_null(_this) && !i_deque_is_null_iterator(pos) && !__i_deque_empty(_this) && __i_deque_iterator_in_range(_this, pos)) /* _this->end.cur != pos.cur */
        return __i_deque_replace_it(_this, pos, data);
    return false;
}

HEADER_STATIC_INLINE /* JDSC_LOGIC_FRAGMENT */ /* Because of performance */
bool __i_deque_replace_index(i_deque_t* _this, deque_index_t index, deque_data_t data)
{
    return __i_deque_replace(_this, __i_deque_advance(_this->begin, index).cur, data);
}

HEADER_STATIC_INLINE
bool i_deque_replace_index(i_deque_t* _this, deque_index_t index, deque_data_t data)
{
    if (!is_null(_this) && index < (deque_index_t)__i_deque_size(_this))
        return __i_deque_replace_index(_this, index, data);
    return false;
}





#include <sort/sort_macro.h>

HEADER_STATIC_INLINE
bool i_deque_iter_lt(deque_iterator_t a, deque_iterator_t b)
{
    if (a.bkt != b.bkt)
        return a.bkt < b.bkt;
    return a.cur < b.cur;
}

#define __i_deque_sort_it            deque_iterator_t
#define __i_deque_sort_add(it, n)    __i_deque_advance((it), (deque_size_t)(n))
#define __i_deque_sort_next(it)      __i_deque_next(it)
#define __i_deque_sort_prev(it)      __i_deque_prev(it)
#define __i_deque_sort_dist(a, b)    __i_deque_iterator_distance((a), (b))
#define __i_deque_sort_eq(a, b)      ((a).cur == (b).cur)
#define __i_deque_sort_lt(a, b)      i_deque_iter_lt((a), (b))
#define __i_deque_sort_get(type, it) (*(type*)((it).cur))

#define __i_deque_sort_define_move(name, type, less, move)                    \
    __i_sort_define(name, type, less, move, __i_deque_sort_it,                \
                    __i_deque_sort_add, __i_deque_sort_next,                  \
                    __i_deque_sort_prev, __i_deque_sort_dist,                 \
                    __i_deque_sort_eq, __i_deque_sort_lt,                     \
                    __i_deque_sort_get)                                       \
    HEADER_STATIC_INLINE void name(deque_iterator_t _first,                   \
                                   deque_iterator_t _last)                    \
    {                                                                         \
        __algo_sort_##name((_first), (_last));                                \
    }                                                                         \
    HEADER_STATIC_INLINE bool name##_sorted(deque_iterator_t _first,          \
                                            deque_iterator_t _last)           \
    {                                                                         \
        return __algo_sort_##name##_sorted((_first), (_last));                \
    }

#define __i_deque_sort_define(name, type, less)                               \
    __i_deque_sort_define_move(name, type, less, __i_sort_default_move)





deque_size_t __i_deque_max_size(const i_deque_t* _this);
uint8_t* __i_deque_push_back_bkt_alloc(i_deque_t* _this);
uint8_t* __i_deque_push_front_bkt_alloc(i_deque_t* _this);
void __i_deque_pop_back_bkt_free(i_deque_t* _this);
void __i_deque_pop_front_bkt_free(i_deque_t* _this);
deque_iterator_t __i_deque_insert(i_deque_t* _this, deque_iterator_t pos, deque_data_t data);
deque_iterator_t i_deque_insert_n(i_deque_t* _this, deque_iterator_t pos, deque_size_t n, deque_data_t data);
deque_iterator_t i_deque_insert_range(i_deque_t* _this, deque_iterator_t pos, deque_iterator_t iterator_begin, deque_iterator_t iterator_end);
deque_iterator_t __i_deque_erase(i_deque_t* _this, deque_iterator_t pos);
deque_iterator_t __i_deque_erase_range(i_deque_t* _this, deque_iterator_t iterator_begin, deque_iterator_t iterator_end);
deque_iterator_t i_deque_find(const i_deque_t* _this, deque_data_t data);
deque_count_t    i_deque_count(const i_deque_t* _this, deque_data_t data);
deque_size_t     i_deque_remove(i_deque_t* _this, deque_data_t data);
deque_size_t     i_deque_remove_if(i_deque_t* _this, remove_if_condition cond);
bool             i_deque_assign(i_deque_t* _this, deque_size_t n, deque_data_t data);
bool             i_deque_assign_range(i_deque_t* _this, deque_iterator_t iterator_begin, deque_iterator_t iterator_end);
bool             i_deque_resize(i_deque_t* _this, deque_size_t n, deque_data_t default_data);
void             i_deque_shrink_to_fit(i_deque_t* _this);
deque_size_t     i_deque_clear(i_deque_t* _this);

HEADER_STATIC_INLINE
deque_size_t i_deque_max_size(const i_deque_t* _this)
{
    return !is_null(_this) ? __i_deque_max_size(_this) : -1;
}

HEADER_STATIC_INLINE
bool __i_deque_push_back(i_deque_t* _this, deque_data_t data)
{
    uint8_t* slot;

    if (!is_null(_this->ops) && !is_null(_this->ops->valid_data) && !_this->ops->valid_data(data))
        return false;

    if (_this->end.cur != __i_deque_ptr_sub(_this->end.end, 1, _this->step)) {
        if (!__i_deque_slot_write(_this, _this->end.cur, data))
            return false;
        _this->end.cur = __i_deque_ptr_add(_this->end.cur, 1, _this->step);
        return true;
    }

    slot = __i_deque_push_back_bkt_alloc(_this);
    if (is_null(slot))
        return false;

    if (!__i_deque_slot_write(_this, slot, data)) {
        __i_deque_pop_back_bkt_free(_this);
        return false;
    }
    return true;
}

HEADER_STATIC_INLINE
bool i_deque_push_back(i_deque_t* _this, deque_data_t data)
{
    if (!is_null(_this))
        return __i_deque_push_back(_this, data);
    return false;
}

HEADER_STATIC_INLINE
bool __i_deque_push_front(i_deque_t* _this, deque_data_t data)
{
    uint8_t* slot;

    if (!is_null(_this->ops) && !is_null(_this->ops->valid_data) && !_this->ops->valid_data(data))
        return false;

    if (_this->begin.cur != _this->begin.begin) {
        _this->begin.cur = __i_deque_ptr_sub(_this->begin.cur, 1, _this->step);
        if (!__i_deque_slot_write(_this, _this->begin.cur, data)) {
            _this->begin.cur = __i_deque_ptr_add(_this->begin.cur, 1, _this->step);
            return false;
        }
        return true;
    }

    slot = __i_deque_push_front_bkt_alloc(_this);
    if (is_null(slot))
        return false;

    if (!__i_deque_slot_write(_this, slot, data)) {
        __i_deque_pop_front_bkt_free(_this);
        return false;
    }
    return true;
}

HEADER_STATIC_INLINE
bool i_deque_push_front(i_deque_t* _this, deque_data_t data)
{
    if (!is_null(_this))
        return __i_deque_push_front(_this, data);
    return false;
}

HEADER_STATIC_INLINE
void __i_deque_pop_back(i_deque_t* _this)
{
    JDSC_ASSERT(!__i_deque_empty(_this));

    if (is_null(_this->ops) || is_null(_this->ops->free_data)) {
        if (_this->end.cur != _this->end.begin)
            _this->end.cur = __i_deque_ptr_sub(_this->end.cur, 1, _this->step);
        else
            __i_deque_pop_back_bkt_free(_this);
    } else {
        if (_this->end.cur != _this->end.begin)
            _this->end.cur = __i_deque_ptr_sub(_this->end.cur, 1, _this->step);
        else
            __i_deque_pop_back_bkt_free(_this);

        _this->ops->free_data((deque_data_t*)_this->end.cur);
    }
}

HEADER_STATIC_INLINE
void i_deque_pop_back(i_deque_t* _this)
{
    if (!is_null(_this))
        __i_deque_pop_back(_this);
}

HEADER_STATIC_INLINE
void __i_deque_pop_front(i_deque_t* _this)
{
    JDSC_ASSERT(!__i_deque_empty(_this));

    if (is_null(_this->ops) || is_null(_this->ops->free_data)) {
        if (_this->begin.cur != __i_deque_ptr_sub(_this->begin.end, 1, _this->step))
            _this->begin.cur = __i_deque_ptr_add(_this->begin.cur, 1, _this->step);
        else
            __i_deque_pop_front_bkt_free(_this);
    } else {
        _this->ops->free_data((deque_data_t*)_this->begin.cur);

        if (_this->begin.cur != __i_deque_ptr_sub(_this->begin.end, 1, _this->step))
            _this->begin.cur = __i_deque_ptr_add(_this->begin.cur, 1, _this->step);
        else
            __i_deque_pop_front_bkt_free(_this);
    }
}

HEADER_STATIC_INLINE
void i_deque_pop_front(i_deque_t* _this)
{
    if (!is_null(_this))
        __i_deque_pop_front(_this);
}

HEADER_STATIC_INLINE
deque_iterator_t i_deque_insert(i_deque_t* _this, deque_iterator_t pos, deque_data_t data)
{
    if (is_null(_this) || i_deque_is_null_iterator(pos))
        return i_deque_null_iterator();

    if (_this->begin.cur == pos.cur) {
        if (__i_deque_push_front(_this, data))
            return _this->begin;
        return i_deque_null_iterator();
    }

    if (_this->end.cur == pos.cur) {
        if (__i_deque_push_back(_this, data))
            return __i_deque_prev(_this->end);
        return i_deque_null_iterator();
    }

    return __i_deque_insert(_this, pos, data);
}

HEADER_STATIC_INLINE
deque_iterator_t i_deque_erase(i_deque_t* _this, deque_iterator_t pos)
{
    if (is_null(_this) || i_deque_is_null_iterator(pos) 
        || _this->end.cur == pos.cur || __i_deque_empty(_this))
        return i_deque_null_iterator();

    if (_this->begin.cur == pos.cur) {
        __i_deque_pop_front(_this);
        return _this->begin;
    }

    if (__i_deque_prev(_this->end).cur == pos.cur) {
        __i_deque_pop_back(_this);
        return _this->end;
    }

    return __i_deque_erase(_this, pos);
}

HEADER_STATIC_INLINE
deque_iterator_t i_deque_erase_range(i_deque_t* _this, deque_iterator_t iterator_begin, deque_iterator_t iterator_end)
{
    if (is_null(_this)
        || i_deque_is_null_iterator(iterator_begin)
        || i_deque_is_null_iterator(iterator_end))
        return i_deque_null_iterator();

    if (_this->begin.cur == iterator_begin.cur) {
        while (iterator_end.cur != _this->begin.cur)
            __i_deque_pop_front(_this);
        return _this->begin;
    }

    if (_this->end.cur == iterator_end.cur) {
        while (iterator_begin.cur != _this->end.cur)
            __i_deque_pop_back(_this);
        return _this->end;
    }

    return __i_deque_erase_range(_this, iterator_begin, iterator_end);
}

HEADER_STATIC_INLINE
void i_deque_swap(i_deque_t* _this, i_deque_t* other)
{
    deque_bcount_t bkt_count;
    deque_iterator_t it;
    uint8_t** bkt;

    if (is_null(_this) || is_null(other) || _this == other)
        return ;

    JDSC_ASSERT(   0 == memcmp(&_this->ops_obj, &other->ops_obj, sizeof(_this->ops_obj)) /* Include sso */
                && __sequence_container_dtype_swap_compatible(_this->dtype, other->dtype)
                && _this->step     == other->step
                && _this->align    == other->align
                && _this->bkt_size == other->bkt_size);

    bkt = _this->bkt;
    _this->bkt = other->bkt;
    other->bkt = bkt;

    bkt_count = _this->bkt_count;
    _this->bkt_count = other->bkt_count;
    other->bkt_count = bkt_count;

    it = _this->begin;
    _this->begin = other->begin;
    other->begin = it;

    it = _this->end;
    _this->end = other->end;
    other->end = it;
}

#endif /* __J_I_DEQUE_H */
