extern bool nosmoke;

void ApplyKfox() {
    if (Config.ExtraMenu.NoSmoke) {
    kFox::SetSearchRange(RegionType::ANONYMOUS);
    kFox::MemorySearch("300000045", Type::TYPE_DWORD);
    kFox::MemoryOffset("300000045", 4, Type::TYPE_DWORD);
    kFox::MemoryWrite("0", 0, Type::TYPE_DWORD);
    
    kFox::SetSearchRange(RegionType::ANONYMOUS);
    kFox::MemorySearch("300000065", Type::TYPE_DWORD);
    kFox::MemoryOffset("300000065", 4, Type::TYPE_DWORD);
    kFox::MemoryWrite("0", 0, Type::TYPE_DWORD);
    
    kFox::SetSearchRange(RegionType::ANONYMOUS);
    kFox::MemorySearch("300000090", Type::TYPE_DWORD);
    kFox::MemoryOffset("300000090", 4, Type::TYPE_DWORD);
    kFox::MemoryWrite("0", 0, Type::TYPE_DWORD);
    
    kFox::ClearResult();
    nosmoke = true;
}
}
