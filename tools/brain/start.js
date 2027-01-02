const root=document.querySelector('main')
brain120(root,(de)=>de,()=>null)
root.querySelector('details').open=true
root.querySelector('select').value='local'
root.querySelector('select').dispatchEvent(new Event('change'))
root.querySelector('input[type=checkbox]').parentElement.hidden=true
