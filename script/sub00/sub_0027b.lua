if CheckGameFlag(573) == true then
  ChangeScript("/script/sub00/sub_0027g.lbn")
  return
elseif CheckGameFlag(576) == true then
  SubItem(22, 15, 1)
  ChangeScript("/script/sub00/sub_0027h.lbn")
  return
elseif CheckGameFlag(575) == true then
  ChangeScript("/script/sub00/sub_0027g.lbn")
  return
elseif CheckGameFlag(572) == true then
  ChangeScript("/script/sub00/sub_0027f.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0027g.lbn")
  return
end
