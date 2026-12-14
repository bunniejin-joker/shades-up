// All text and download links work without scripts. This preview is local to the page.
const menuButton = document.querySelector('.menu-button')
const nav = document.querySelector('.nav')
const menu = document.getElementById('menu')
const narrow = window.matchMedia('(max-width: 820px)')
const isOpen = () => menuButton.getAttribute('aria-expanded') === 'true'

function setMenu(open) {
  menuButton.setAttribute('aria-expanded', String(open))
  menu.hidden = narrow.matches && !open
}
setMenu(false)
nav.classList.add('enhanced')
menuButton.addEventListener('click', event => {
  setMenu(!isOpen())
  if (isOpen() && event.detail === 0) menu.querySelector('a').focus()
})
narrow.addEventListener('change', () => setMenu(false))
document.addEventListener('click', event => {
  if (isOpen() && (!nav.contains(event.target) || event.target.closest('a'))) setMenu(false)
})
document.addEventListener('focusin', event => {
  if (isOpen() && !nav.contains(event.target)) setMenu(false)
})
document.addEventListener('keydown', event => {
  if (event.key === 'Escape' && isOpen()) {
    setMenu(false)
    menuButton.focus()
  }
})

const form = document.getElementById('fit')
const sliders = [...form.querySelectorAll('input')]
const reset = document.getElementById('reset')
const frame = document.getElementById('frames')

function renderFit() {
  const [height, forward, tilt] = sliders.map(slider => {
    const number = slider.valueAsNumber
    const unit = slider.id === 'tilt' ? '°' : ' mm'
    const value = (number > 0 ? '+' : '') + number + unit
    slider.nextElementSibling.value = value
    slider.setAttribute('aria-valuetext', value)
    const pos = (number - Number(slider.min)) / (Number(slider.max) - Number(slider.min))
    slider.style.setProperty('--fill', (pos * 100) + '%')
    return number
  })
  frame.style.transform = 'translateY(' + (-height * 3.5) + '%) scale(' + (1 + forward * .018) + ') perspective(540px) rotateX(' + (-tilt * 2.6) + 'deg)'
}
form.addEventListener('input', renderFit)
reset.addEventListener('click', () => {
  form.reset()
  renderFit()
})
renderFit()
form.hidden = false
reset.hidden = false
