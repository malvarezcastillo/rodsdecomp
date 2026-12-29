if CheckGameFlag(1913) == true and GetItemNum(1, 7) >= 1 and GetItemNum(1, 22) >= 1 and GetItemNum(1, 27) >= 1 then
  SubItem(1, 7, 1)
  SubItem(1, 22, 1)
  SubItem(1, 27, 1)
  ChangeScript("/script/sub00/sub_0020f.lbn")
  return
elseif CheckGameFlag(1913) == true then
  ChangeScript("/script/sub00/sub_0020e.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0020d.lbn")
  return
end
