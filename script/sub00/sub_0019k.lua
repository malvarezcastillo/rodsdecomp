if CheckGameFlag(540) == true then
  ChangeScript("/script/sub00/sub_0019f.lbn")
  return
elseif CheckGameFlag(539) == true then
  SubItem(22, 11, 1)
  ChangeScript("/script/sub00/sub_0019e.lbn")
  return
elseif CheckGameFlag(536) == true and CheckGameFlag(538) == true then
  ChangeScript("/script/sub00/sub_0019f.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0019h.lbn")
  return
end
