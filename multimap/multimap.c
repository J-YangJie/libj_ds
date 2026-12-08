/*
  Multimap Implementations
  Copyright (C) 2021  YangJie <yangjie98765@yeah.net>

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

#include <multimap/multimap.h>

#include <_log.h>
#include <_memory.h>
#include <_compiler_inter.h>
#include <linux/_types.h>
#include <linux/_compiler.h>
#include <iterator/rbtree_iterator.h>

typedef struct multimap_node {
    multimap_key_t key;
    multimap_value_t value;
    struct rb_node node;
} multimap_node_t;

JDSC_STATIC_ASSERT(offsetof(multimap_node_t, key)   == offsetof(multimap_iterator_kv_t, key),     "multimap node key vs iterator kv key offset mismatch");
JDSC_STATIC_ASSERT(offsetof(multimap_node_t, value) == offsetof(multimap_iterator_kv_t, value),   "multimap node value vs iterator kv value offset mismatch");
JDSC_STATIC_ASSERT(sizeof(multimap_iterator_kv_t)   <= sizeof(multimap_node_t),                   "iterator kv larger than multimap node");

JDSC_STATIC_ASSERT(offsetof(multimap_node_t, key)   == offsetof(multimap_r_iterator_kv_t, key),   "multimap node key vs reverse iterator kv key offset mismatch");
JDSC_STATIC_ASSERT(offsetof(multimap_node_t, value) == offsetof(multimap_r_iterator_kv_t, value), "multimap node value vs reverse iterator kv value offset mismatch");
JDSC_STATIC_ASSERT(sizeof(multimap_r_iterator_kv_t) <= sizeof(multimap_node_t),                   "reverse iterator kv larger than multimap node");

struct multimap {
    const class_multimap_ops_t* ops;
    struct rb_root root;
    multimap_size_t size;
    class_multimap_ops_t ops_obj;
};

#define TAG "[multimap]"

#define multimap_entry(ptr) rb_entry((ptr), struct multimap_node, node)

static JDSC_INLINE_FORCE_POLICY multimap_node_t* multimap_find(const multimap_t* _this, multimap_key_t key);
static JDSC_INLINE_FORCE multimap_node_t* __multimap_end(const multimap_t* _this);
static JDSC_INLINE_FORCE multimap_node_t* __multimap_next(const multimap_t* _this, const multimap_node_t* node);

static JDSC_INLINE_FORCE
multimap_size_t __multimap_size(const multimap_t* _this)
{
    return _this->size;
}

static JDSC_INLINE_FORCE
multimap_size_t _multimap_size(const multimap_t* _this)
{
    if (unlikely(is_null(_this)))
        return -1;
    return __multimap_size(_this);
}

static
multimap_count_t multimap_count(const multimap_t* _this, multimap_key_t key)
{
    multimap_count_t ret = 0;
    multimap_node_t* t = multimap_find(_this, key);

    if (is_null(t))
        return -1;

    if (__multimap_end(_this) == t)
        return 0;

    /*
     *  TODO: The current way of writing code will result in low performance. It's
     *  necessary to balance the memory usage and performance for optimization.
     */
    if (is_null(_this->ops) || is_null(_this->ops_obj.__lt)) {
        for (; __multimap_end(_this) != t; t = __multimap_next(_this, t)) {
            if (key != t->key)
                break;

            ret++;
        }
    } else {
        for (; __multimap_end(_this) != t; t = __multimap_next(_this, t)) {
            if (_this->ops_obj.__lt(key, t->key) || _this->ops_obj.__lt(t->key, key))
                break;

            ret++;
        }
    }
    return ret;
}

#if 0
static JDSC_INLINE_FORCE JDSC_ONLY_WRAPPER JDSC_NO_ITERATOR
multimap_node_t* ___multimap_first(const multimap_t* _this)
{
    struct rb_node* t = rb_first(&_this->root);
    return is_null(t) ? NULL : multimap_entry(t);
}

static JDSC_INLINE_FORCE JDSC_ONLY_WRAPPER JDSC_NO_ITERATOR
multimap_node_t* ___multimap_last(const multimap_t* _this)
{
    struct rb_node* t = rb_last(&_this->root);
    return is_null(t) ? NULL : multimap_entry(t);
}
#endif

#if 1
__RBTREE_ITERATOR_TEMPLATE(multimap)
#else
static JDSC_INLINE_FORCE
multimap_node_t* __multimap_end(const multimap_t* _this)
{
    return (multimap_node_t*)iterator_end();
}

static JDSC_INLINE_FORCE
multimap_node_t* __multimap_begin(const multimap_t* _this)
{
    multimap_node_t* t = ___multimap_first(_this);
    return is_null(t) ? __multimap_end(_this) : t;
}

static JDSC_INLINE_FORCE
multimap_node_t* _multimap_begin(const multimap_t* _this)
{
    if (unlikely(is_null(_this)))
        return NULL;
    return __multimap_begin(_this);
}

static JDSC_INLINE_FORCE
multimap_node_t* __multimap_next(const multimap_t* _this, const multimap_node_t* node)
{
    struct rb_node* t;

    JDSC_ASSERT(!RB_EMPTY_ROOT(&_this->root));
    JDSC_ASSERT(__multimap_end(_this) != node);

#if JDSC_ITERATOR_ERR_NULL
    if (unlikely(__multimap_end(_this) == node))
        return NULL;
#endif /* JDSC_ITERATOR_ERR_NULL */

    /*
     *  The input parameter is `iterator`, and there's no need
     *  to check whether it equals `rend`
     */

    /*
     *  This check should come after `end` or `rend`.
     *  This is a pre-judgment condition for `rb_next` or `rb_prev`
     */
    JDSC_ASSERT(!RB_EMPTY_NODE(&node->node));

    t = rb_next(&node->node);
    return is_null(t) ? __multimap_end(_this) : multimap_entry(t);
}

static JDSC_INLINE_FORCE
multimap_node_t* _multimap_next(const multimap_t* _this, const multimap_node_t* node)
{
    if (unlikely(is_null(_this) || is_null(node)))
        return NULL;
    return __multimap_next(_this, node);
}

static JDSC_INLINE_FORCE_POLICY
multimap_node_t* __multimap_prev(const multimap_t* _this, const multimap_node_t* node)
{
    struct rb_node* t;

    JDSC_ASSERT(!RB_EMPTY_ROOT(&_this->root));

    if (unlikely(__multimap_end(_this) == node))
        return ___multimap_last(_this); /* Err: since the `ds` is non-empty, 
                                                the return value includes the error case of `NULL` */

    /*
     *  This check should come after `end` or `rend`.
     *  This is a pre-judgment condition for `rb_next` or `rb_prev`
     */
    JDSC_ASSERT(!RB_EMPTY_NODE(&node->node));

    t = rb_prev(&node->node);
    JDSC_ASSERT(!is_null(t));

#if JDSC_ITERATOR_ERR_NULL
    return is_null(t) ? NULL : multimap_entry(t);
#else
    return multimap_entry(t);
#endif /* JDSC_ITERATOR_ERR_NULL */

}

static JDSC_INLINE_FORCE
multimap_node_t* _multimap_prev(const multimap_t* _this, const multimap_node_t* node)
{
    if (unlikely(is_null(_this) || is_null(node)))
        return NULL;
    return __multimap_prev(_this, node);
}

static JDSC_INLINE_FORCE
multimap_node_t* __multimap_rend(const multimap_t* _this)
{
    return (multimap_node_t*)iterator_rend();
}

static JDSC_INLINE_FORCE
multimap_node_t* __multimap_rbegin(const multimap_t* _this)
{
    multimap_node_t* t = ___multimap_last(_this);
    return is_null(t) ? __multimap_rend(_this) : t;
}

static JDSC_INLINE_FORCE
multimap_node_t* _multimap_rbegin(const multimap_t* _this)
{
    if (unlikely(is_null(_this)))
        return NULL;
    return __multimap_rbegin(_this);
}

static JDSC_INLINE_FORCE
multimap_node_t* __multimap_rnext(const multimap_t* _this, const multimap_node_t* node)
{
    struct rb_node* t;

    JDSC_ASSERT(!RB_EMPTY_ROOT(&_this->root));
    JDSC_ASSERT(__multimap_rend(_this) != node);

#if JDSC_ITERATOR_ERR_NULL
    if (unlikely(__multimap_rend(_this) == node))
        return NULL;
#endif /* JDSC_ITERATOR_ERR_NULL */

    /*
     *  The input parameter is `reverse_iterator`, and there's no need
     *  to check whether it equals `end`
     */

    /*
     *  This check should come after `end` or `rend`.
     *  This is a pre-judgment condition for `rb_next` or `rb_prev`
     */
    JDSC_ASSERT(!RB_EMPTY_NODE(&node->node));

    t = rb_prev(&node->node);
    return is_null(t) ? __multimap_rend(_this) : multimap_entry(t);
}

static JDSC_INLINE_FORCE
multimap_node_t* _multimap_rnext(const multimap_t* _this, const multimap_node_t* node)
{
    if (unlikely(is_null(_this) || is_null(node)))
        return NULL;
    return __multimap_rnext(_this, node);
}

static JDSC_INLINE_FORCE_POLICY
multimap_node_t* __multimap_rprev(const multimap_t* _this, const multimap_node_t* node)
{
    struct rb_node* t;

    JDSC_ASSERT(!RB_EMPTY_ROOT(&_this->root));

    if (unlikely(__multimap_rend(_this) == node))
        return ___multimap_first(_this); /* Err: since the `ds` is non-empty, 
                                                the return value includes the error case of `NULL` */

    /*
     *  This check should come after `end` or `rend`.
     *  This is a pre-judgment condition for `rb_next` or `rb_prev`
     */
    JDSC_ASSERT(!RB_EMPTY_NODE(&node->node));

    t = rb_next(&node->node);
    JDSC_ASSERT(!is_null(t));

#if JDSC_ITERATOR_ERR_NULL
    return is_null(t) ? NULL : multimap_entry(t);
#else
    return multimap_entry(t);
#endif /* JDSC_ITERATOR_ERR_NULL */

}

static JDSC_INLINE_FORCE
multimap_node_t* _multimap_rprev(const multimap_t* _this, const multimap_node_t* node)
{
    if (unlikely(is_null(_this) || is_null(node)))
        return NULL;
    return __multimap_rprev(_this, node);
}
#endif

static JDSC_ONLY_WRAPPER JDSC_NO_ITERATOR
multimap_node_t* ___multimap_find(const multimap_t* _this, multimap_key_t key)
{
    struct rb_node* n = _this->root.rb_node;
    multimap_node_t* t;
    multimap_node_t* ret = NULL;

    if (is_null(_this->ops) || is_null(_this->ops_obj.__lt)) {
        while (!is_null(n)) {
            t = multimap_entry(n);

            if (key < t->key) {
                n = n->rb_left;
            } else if (key > t->key) {
                n = n->rb_right;
            } else {
                n = n->rb_left;
                ret = t;
            }
        }
    } else {
        while (!is_null(n)) {
            t = multimap_entry(n);

            if (_this->ops_obj.__lt(key, t->key)) {
                n = n->rb_left;
            } else if (_this->ops_obj.__lt(t->key, key)) {
                n = n->rb_right;
            } else {
                n = n->rb_left;
                ret = t;
            }
        }
    }

    return ret;
}

static JDSC_INLINE_FORCE_POLICY
multimap_node_t* multimap_find(const multimap_t* _this, multimap_key_t key)
{
    multimap_node_t* t;

    if (unlikely(is_null(_this)))
        return NULL;

    if (unlikely(!is_null(_this->ops) && !is_null(_this->ops_obj.valid_key) && !_this->ops_obj.valid_key(key)))
        return NULL;

    t = ___multimap_find(_this, key);
    return is_null(t) ? __multimap_end(_this) : t;
}

static JDSC_ONLY_WRAPPER JDSC_NO_ITERATOR
multimap_node_t* ___multimap_lower_bound(const multimap_t* _this, multimap_key_t key)
{
    struct rb_node* n = _this->root.rb_node;
    multimap_node_t* t;
    multimap_node_t* eq = NULL;
    multimap_node_t* gt = NULL;

    if (is_null(_this->ops) || is_null(_this->ops_obj.__lt)) {
        while (!is_null(n)) {
            t = multimap_entry(n);

            if (key < t->key) {
                n = n->rb_left;
                gt = t;
            } else if (key > t->key) {
                n = n->rb_right;
            } else {
                n = n->rb_left;
                eq = t;
            }
        }
    } else {
        while (!is_null(n)) {
            t = multimap_entry(n);

            if (_this->ops_obj.__lt(key, t->key)) {
                n = n->rb_left;
                gt = t;
            } else if (_this->ops_obj.__lt(t->key, key)) {
                n = n->rb_right;
            } else {
                n = n->rb_left;
                eq = t;
            }
        }
    }

    return is_null(eq) ? gt : eq;
}

static JDSC_INLINE_FORCE_POLICY
multimap_node_t* multimap_lower_bound(const multimap_t* _this, multimap_key_t key)
{
    multimap_node_t* t;

    if (unlikely(is_null(_this)))
        return NULL;

    if (unlikely(!is_null(_this->ops) && !is_null(_this->ops_obj.valid_key) && !_this->ops_obj.valid_key(key)))
        return NULL;

    t = ___multimap_lower_bound(_this, key);
    return is_null(t) ? __multimap_end(_this) : t;
}

static JDSC_ONLY_WRAPPER JDSC_NO_ITERATOR
multimap_node_t* ___multimap_upper_bound(const multimap_t* _this, multimap_key_t key)
{
    struct rb_node* n = _this->root.rb_node;
    multimap_node_t* t;
    multimap_node_t* ret = NULL;

    if (is_null(_this->ops) || is_null(_this->ops_obj.__lt)) {
        while (!is_null(n)) {
            t = multimap_entry(n);

            if (key < t->key) {
                n = n->rb_left;
                ret = t;
            } else if (key > t->key) {
                n = n->rb_right;
            } else {
                n = n->rb_right;
            }
        }
    } else {
        while (!is_null(n)) {
            t = multimap_entry(n);

            if (_this->ops_obj.__lt(key, t->key)) {
                n = n->rb_left;
                ret = t;
            } else if (_this->ops_obj.__lt(t->key, key)) {
                n = n->rb_right;
            } else {
                n = n->rb_right;
            }
        }
    }

    return ret;
}

static JDSC_INLINE_FORCE_POLICY
multimap_node_t* multimap_upper_bound(const multimap_t* _this, multimap_key_t key)
{
    multimap_node_t* t;

    if (unlikely(is_null(_this)))
        return NULL;

    if (unlikely(!is_null(_this->ops) && !is_null(_this->ops_obj.valid_key) && !_this->ops_obj.valid_key(key)))
        return NULL;

    t = ___multimap_upper_bound(_this, key);
    return is_null(t) ? __multimap_end(_this) : t;
}

static JDSC_ONLY_WRAPPER JDSC_NO_ITERATOR
multimap_node_t* ___multimap_insert(multimap_t* _this, multimap_node_t* node)
{
    struct rb_node** n = &_this->root.rb_node;
    struct rb_node* parent = NULL;
    multimap_node_t* t;

    if (is_null(_this->ops) || is_null(_this->ops_obj.__lt)) {
        while (!is_null(*n)) {
            parent = *n;
            t = multimap_entry(parent);

            if (node->key < t->key)
                n = &parent->rb_left;
            else if (node->key > t->key)
                n = &parent->rb_right;
            else
                n = &parent->rb_right;
        }
    } else {
        while (!is_null(*n)) {
            parent = *n;
            t = multimap_entry(parent);

            if (_this->ops_obj.__lt(node->key, t->key))
                n = &parent->rb_left;
            else if (_this->ops_obj.__lt(t->key, node->key))
                n = &parent->rb_right;
            else
                n = &parent->rb_right;
        }
    }

    rb_link_node(&node->node, parent, n);
    rb_insert_color(&node->node, &_this->root);
    _this->size++;
    return node;
}

static
multimap_node_t* multimap_insert(multimap_t* _this, multimap_key_t key, multimap_value_t value)
{
    multimap_node_t* t;
    multimap_node_t* ret;

    if (unlikely(is_null(_this)))
        return NULL;

    if (unlikely(!is_null(_this->ops) && !is_null(_this->ops_obj.valid_value) && !_this->ops_obj.valid_value(value)))
        return NULL;

    if (unlikely(!is_null(_this->ops) && !is_null(_this->ops_obj.valid_key) && !_this->ops_obj.valid_key(key)))
        return NULL;

    t = (multimap_node_t*)p_calloc(1, sizeof(multimap_node_t));
    if (unlikely(is_null(t)))
        return NULL;

    if (is_null(_this->ops) || is_null(_this->ops_obj.copy_key)) {
        t->key = key;
    } else {
        if (unlikely(!_this->ops_obj.copy_key(key, &t->key)))
            goto err_key;
    }

    if (is_null(_this->ops) || is_null(_this->ops_obj.copy_value)) {
        t->value = value;
    } else {
        if (unlikely(!_this->ops_obj.copy_value(value, &t->value)))
            goto err_value;
    }

    ret = ___multimap_insert(_this, t);
    if (t != ret)
        goto err;
    return t;

err:
    if (!is_null(_this->ops) && !is_null(_this->ops_obj.free_value) && !is_null(_this->ops_obj.copy_value))
        _this->ops_obj.free_value(&t->value);
err_value:
    if (!is_null(_this->ops) && !is_null(_this->ops_obj.free_key) && !is_null(_this->ops_obj.copy_key))
        _this->ops_obj.free_key(&t->key);
err_key:
    p_free(t);
    return NULL;
}

static JDSC_INLINE_FORCE JDSC_ONLY_WRAPPER JDSC_NO_ITERATOR
multimap_node_t* ___multimap_erase(multimap_t* _this, multimap_node_t* pos)
{
    rb_erase(&pos->node, &_this->root);
    _this->size--;
    return pos;
}

static
multimap_node_t* multimap_erase(multimap_t* _this, multimap_node_t* pos)
{
    multimap_node_t* t;

    if (unlikely(is_null(_this) || is_null(pos)))
        return NULL;

    /*
     *  The input parameter is `iterator`, and there's no need
     *  to check whether it equals `rend`
     */
    if (unlikely(RB_EMPTY_ROOT(&_this->root) || __multimap_end(_this) == pos)/* || __multimap_rend(_this) == pos*/)
        return NULL;

    t = __multimap_next(_this, pos);
    if (unlikely(is_null(t)))
        return NULL;

    ___multimap_erase(_this, pos);

    if (!is_null(_this->ops) && !is_null(_this->ops_obj.free_key))
        _this->ops_obj.free_key(&pos->key);

    if (!is_null(_this->ops) && !is_null(_this->ops_obj.free_value))
        _this->ops_obj.free_value(&pos->value);

    p_free(pos);

    return t;
}

static
multimap_size_t multimap_remove(multimap_t* _this, multimap_key_t key)
{
    multimap_size_t ret = 0;
    multimap_node_t* t;

    t = multimap_find(_this, key);
    if (unlikely(is_null(t)))
        return -1;

    if (__multimap_end(_this) == t)
        return 0;

    if (is_null(_this->ops) || is_null(_this->ops_obj.__lt)) {
        for (; __multimap_end(_this) != t; ) {
            if (key != t->key)
                break;

            t = multimap_erase(_this, t);
            ret++;
        }
    } else {
        for (; __multimap_end(_this) != t; ) {
            if (_this->ops_obj.__lt(key, t->key) || _this->ops_obj.__lt(t->key, key))
                break;

            t = multimap_erase(_this, t);
            ret++;
        }
    }

    return ret;
}

static
multimap_size_t multimap_remove_if(multimap_t* _this, remove_if_condition_kv cond)
{
    multimap_size_t ret = 0;
    multimap_node_t* t;

    if (unlikely(is_null(_this) || is_null(cond)))
        return -1;

    for (t = __multimap_begin(_this); __multimap_end(_this) != t; ) {
        if (!cond(t->key, t->value)) {
            t = __multimap_next(_this, t);
            continue;
        }

        t = multimap_erase(_this, t);
        ret++;
    }

    return ret;
}

static
multimap_size_t multimap_clear(multimap_t* _this)
{
    multimap_size_t ret = 0;
    multimap_node_t* t;

    if (unlikely(is_null(_this)))
        return -1;

    for (t = __multimap_begin(_this); __multimap_end(_this) != t; ) {
        t = multimap_erase(_this, t);
        ret++;
    }

    return ret;
}

multimap_t* __multimap_new(const class_multimap_ops_t* ops)
{
    multimap_t* multimap = (multimap_t*)p_calloc(1, sizeof(multimap_t));
    if (is_null(multimap))
        return NULL;

    if (!is_null(ops) && !is_null(ops->copy_key)) {
        JDSC_ASSERT(!is_null(ops->free_key));
        if (is_null(ops->free_key)) {
            pr_err("%s: ops->copy_key provided but ops->free_key is null!", __func__);
            goto err;
        }
    }

    if (!is_null(ops) && !is_null(ops->copy_value)) {
        JDSC_ASSERT(!is_null(ops->free_value));
        if (is_null(ops->free_value)) {
            pr_err("%s: ops->copy_value provided but ops->free_value is null!", __func__);
            goto err;
        }
    }

    if (is_null(ops)) {
        multimap->ops = NULL;
    } else {
        multimap->ops_obj = *ops;
        multimap->ops = &multimap->ops_obj;
    }
    multimap->root = RB_ROOT;
    return multimap;

err:
    p_free(multimap);
    return NULL;
}

void __multimap_delete(multimap_t** _this)
{
    if (is_null(_this) || is_null(*_this))
        return;

    multimap_clear(*_this);
    p_free(*_this);
}

#if 0
typedef multimap_iterator_t* (*fp_end)(const multimap_t* _this);
typedef multimap_iterator_t* (*fp_begin)(const multimap_t* _this);
typedef multimap_iterator_t* (*fp_next)(const multimap_t* _this, const multimap_iterator_t* iterator);
typedef multimap_iterator_t* (*fp_prev)(const multimap_t* _this, const multimap_iterator_t* iterator);
typedef multimap_r_iterator_t* (*fp_rend)(const multimap_t* _this);
typedef multimap_r_iterator_t* (*fp_rbegin)(const multimap_t* _this);
typedef multimap_r_iterator_t* (*fp_rnext)(const multimap_t* _this, const multimap_r_iterator_t* r_iterator);
typedef multimap_r_iterator_t* (*fp_rprev)(const multimap_t* _this, const multimap_r_iterator_t* r_iterator);
typedef multimap_iterator_t* (*fp_find)(const multimap_t* _this, multimap_key_t key);
typedef multimap_iterator_t* (*fp_lower_bound)(const multimap_t* _this, multimap_key_t key);
typedef multimap_iterator_t* (*fp_upper_bound)(const multimap_t* _this, multimap_key_t key);
typedef multimap_iterator_t* (*fp_insert)(multimap_t* _this, multimap_key_t key, multimap_value_t value);
typedef multimap_iterator_t* (*fp_erase)(multimap_t* _this, multimap_iterator_t* iterator);

const class_multimap_t* class_multimap_ins(void)
{
    static const class_multimap_t ins = {
        .size        = _multimap_size,
        .count       = multimap_count,
        .end         = (fp_end)__multimap_end,
        .begin       = (fp_begin)_multimap_begin,
        .next        = (fp_next)_multimap_next,
        .prev        = (fp_prev)_multimap_prev,
        .rend        = (fp_rend)__multimap_rend,
        .rbegin      = (fp_rbegin)_multimap_rbegin,
        .rnext       = (fp_rnext)_multimap_rnext,
        .rprev       = (fp_rprev)_multimap_rprev,
        .find        = (fp_find)multimap_find,
        .lower_bound = (fp_lower_bound)multimap_lower_bound,
        .upper_bound = (fp_upper_bound)multimap_upper_bound,
        .insert      = (fp_insert)multimap_insert,
        .erase       = (fp_erase)multimap_erase,
        .remove      = multimap_remove,
        .remove_if   = multimap_remove_if,
        .clear       = multimap_clear,
    };
    return &ins;
}

#else

const class_multimap_t* class_multimap_ins(void)
{
    static const class_multimap_t ins = {
        .size        = cmultimap_size,
        .count       = cmultimap_count,
        .end         = cmultimap_end,
        .begin       = cmultimap_begin,
        .next        = cmultimap_next,
        .prev        = cmultimap_prev,
        .rend        = cmultimap_rend,
        .rbegin      = cmultimap_rbegin,
        .rnext       = cmultimap_rnext,
        .rprev       = cmultimap_rprev,
        .find        = cmultimap_find,
        .lower_bound = cmultimap_lower_bound,
        .upper_bound = cmultimap_upper_bound,
        .insert      = cmultimap_insert,
        .erase       = cmultimap_erase,
        .remove      = cmultimap_remove,
        .remove_if   = cmultimap_remove_if,
        .clear       = cmultimap_clear,
    };
    return &ins;
}
#endif /* 0 */





multimap_size_t cmultimap_size(const multimap_t* _this)
{
    return _multimap_size(_this);
}

multimap_count_t cmultimap_count(const multimap_t* _this, multimap_key_t key)
{
    return multimap_count(_this, key);
}

multimap_iterator_t cmultimap_end(const multimap_t* _this)
{
    multimap_iterator_t it;
    it.d = (multimap_iterator_kv_t*)__multimap_end(_this);
    it.private_data = (void*)_this;
    return it;
}

multimap_iterator_t cmultimap_begin(const multimap_t* _this)
{
    multimap_iterator_t it;
    it.d = (multimap_iterator_kv_t*)_multimap_begin(_this);
    it.private_data = (void*)_this;
    return it;
}

multimap_iterator_t cmultimap_next(const multimap_iterator_t iterator)
{
    multimap_iterator_t it;
    it.d = (multimap_iterator_kv_t*)_multimap_next((const multimap_t*)iterator.private_data, (const multimap_node_t*)iterator.d);
    it.private_data = iterator.private_data;
    return it;
}

multimap_iterator_t cmultimap_prev(const multimap_iterator_t iterator)
{
    multimap_iterator_t it;
    it.d = (multimap_iterator_kv_t*)_multimap_prev((const multimap_t*)iterator.private_data, (const multimap_node_t*)iterator.d);
    it.private_data = iterator.private_data;
    return it;
}

multimap_r_iterator_t cmultimap_rend(const multimap_t* _this)
{
    multimap_r_iterator_t it;
    it.d = (multimap_r_iterator_kv_t*)__multimap_rend(_this);
    it.private_data = (void*)_this;
    return it;
}

multimap_r_iterator_t cmultimap_rbegin(const multimap_t* _this)
{
    multimap_r_iterator_t it;
    it.d = (multimap_r_iterator_kv_t*)_multimap_rbegin(_this);
    it.private_data = (void*)_this;
    return it;
}

multimap_r_iterator_t cmultimap_rnext(const multimap_r_iterator_t r_iterator)
{
    multimap_r_iterator_t it;
    it.d = (multimap_r_iterator_kv_t*)_multimap_rnext((const multimap_t*)r_iterator.private_data, (const multimap_node_t*)r_iterator.d);
    it.private_data = r_iterator.private_data;
    return it;
}

multimap_r_iterator_t cmultimap_rprev(const multimap_r_iterator_t r_iterator)
{
    multimap_r_iterator_t it;
    it.d = (multimap_r_iterator_kv_t*)_multimap_rprev((const multimap_t*)r_iterator.private_data, (const multimap_node_t*)r_iterator.d);
    it.private_data = r_iterator.private_data;
    return it;
}

multimap_iterator_t cmultimap_find(const multimap_t* _this, multimap_key_t key)
{
    multimap_iterator_t it;
    it.d = (multimap_iterator_kv_t*)multimap_find(_this, key);
    it.private_data = (void*)_this;
    return it;
}

multimap_iterator_t cmultimap_lower_bound(const multimap_t* _this, multimap_key_t key)
{
    multimap_iterator_t it;
    it.d = (multimap_iterator_kv_t*)multimap_lower_bound(_this, key);
    it.private_data = (void*)_this;
    return it;
}

multimap_iterator_t cmultimap_upper_bound(const multimap_t* _this, multimap_key_t key)
{
    multimap_iterator_t it;
    it.d = (multimap_iterator_kv_t*)multimap_upper_bound(_this, key);
    it.private_data = (void*)_this;
    return it;
}

multimap_iterator_t cmultimap_insert(multimap_t* _this, multimap_key_t key, multimap_value_t value)
{
    multimap_iterator_t it;
    it.d = (multimap_iterator_kv_t*)multimap_insert(_this, key, value);
    it.private_data = _this;
    return it;
}

multimap_iterator_t cmultimap_erase(multimap_t* _this, multimap_iterator_t iterator)
{
    multimap_iterator_t it;
    it.d = (multimap_iterator_kv_t*)multimap_erase(_this, (multimap_node_t*)iterator.d);
    it.private_data = _this;
    return it;
}

multimap_size_t cmultimap_remove(multimap_t* _this, multimap_key_t key)
{
    return multimap_remove(_this, key);
}

multimap_size_t cmultimap_remove_if(multimap_t* _this, remove_if_condition_kv cond)
{
    return multimap_remove_if(_this, cond);
}

multimap_size_t cmultimap_clear(multimap_t* _this)
{
    return multimap_clear(_this);
}

